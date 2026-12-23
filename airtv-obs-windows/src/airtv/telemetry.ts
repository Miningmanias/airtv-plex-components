export interface VideoFormat { codec: 'H264'; width: number; height: number; scan: 'interlaced' | 'progressive' }

class Bits {
  private offset = 0;
  constructor(private bytes: Buffer) {}
  read(count: number): number {
    if (count > 32 || this.offset + count > this.bytes.length * 8) throw new Error('Truncated SPS');
    let value = 0;
    while (count--) { value = value * 2 + ((this.bytes[this.offset >>> 3]! >>> (7 - (this.offset & 7))) & 1); this.offset++; }
    return value;
  }
  ue(): number { let zeros = 0; while (!this.read(1)) if (++zeros > 24) throw new Error('Invalid SPS'); return 2 ** zeros - 1 + this.read(zeros); }
  se(): number { const value = this.ue(); return value & 1 ? (value + 1) / 2 : -value / 2; }
}

/** Read dimensions from an H.264 SPS, including cropping and field coding. */
export function parseSps(nal: Buffer): VideoFormat | undefined {
  try {
    if ((nal[0]! & 31) !== 7 || nal.length > 4096) return;
    const rbsp: number[] = [];
    for (let i = 1; i < nal.length; i++) {
      if (nal[i] === 3 && i >= 3 && nal[i - 1] === 0 && nal[i - 2] === 0) continue;
      rbsp.push(nal[i]!);
    }
    const bits = new Bits(Buffer.from(rbsp));
    const profile = bits.read(8); bits.read(8); bits.read(8); bits.ue();
    let chroma = 1, separate = 0;
    if ([100, 110, 122, 244, 44, 83, 86, 118, 128, 138, 139, 134, 135].includes(profile)) {
      chroma = bits.ue(); if (chroma > 3) return;
      if (chroma === 3) separate = bits.read(1);
      bits.ue(); bits.ue(); bits.read(1);
      if (bits.read(1)) for (let i = 0; i < (chroma === 3 ? 12 : 8); i++) {
        if (!bits.read(1)) continue;
        let last = 8, next = 8;
        for (let j = 0; j < (i < 6 ? 16 : 64); j++) { if (next) next = (last + bits.se() + 256) % 256; last = next || last; }
      }
    }
    bits.ue(); const order = bits.ue();
    if (order === 0) bits.ue();
    else if (order === 1) { bits.read(1); bits.se(); bits.se(); const cycle = bits.ue(); if (cycle > 256) return; for (let i = 0; i < cycle; i++) bits.se(); }
    else if (order > 2) return;
    bits.ue(); bits.read(1);
    const mbWidth = bits.ue() + 1, mapHeight = bits.ue() + 1;
    const frameOnly = bits.read(1); if (!frameOnly) bits.read(1);
    bits.read(1);
    let left = 0, right = 0, top = 0, bottom = 0;
    if (bits.read(1)) { left = bits.ue(); right = bits.ue(); top = bits.ue(); bottom = bits.ue(); }
    const arrayType = separate ? 0 : chroma;
    const cropX = arrayType === 0 || arrayType === 3 ? 1 : 2;
    const cropY = (arrayType === 1 ? 2 : 1) * (2 - frameOnly);
    const width = mbWidth * 16 - (left + right) * cropX;
    const height = mapHeight * 16 * (2 - frameOnly) - (top + bottom) * cropY;
    if (width < 16 || height < 16 || width > 8192 || height > 8192) return;
    return { codec: 'H264', width, height, scan: frameOnly ? 'progressive' : 'interlaced' };
  } catch { return; } // Diagnostics must never interrupt playback.
}

/** Passive, bounded inspection of decoded TS. Does not alter the stream. */
export class StreamTelemetry {
  bytes = 0;
  video: VideoFormat | undefined;
  firstMediaAt: number | undefined;
  lastMediaAt: number | undefined;
  private ts = Buffer.alloc(0);
  private elementary = Buffer.alloc(0);
  private videoPid: number | undefined;
  private lastSampleAt: number;
  private lastSampleBytes = 0;
  constructor(readonly startedAt = performance.now()) { this.lastSampleAt = startedAt; }
  push(chunk: Buffer, now = performance.now()) {
    this.bytes += chunk.length;
    this.firstMediaAt ??= now; this.lastMediaAt = now;
    this.ts = Buffer.concat([this.ts, chunk]);
    let offset = 0;
    for (; offset + 188 <= this.ts.length; offset += 188) {
      const packet = this.ts.subarray(offset, offset + 188);
      if (packet[0] !== 0x47 || (packet[1]! & 0x80)) continue;
      const control = (packet[3]! >>> 4) & 3;
      if (!(control & 1)) continue;
      let start = 4 + (control & 2 ? 1 + packet[4]! : 0);
      if (start >= 188) continue;
      const pid = ((packet[1]! & 31) << 8) | packet[2]!;
      if (packet[1]! & 0x40) {
        if (packet[start] !== 0 || packet[start + 1] !== 0 || packet[start + 2] !== 1) continue;
        const streamId = packet[start + 3]!;
        if (streamId < 0xe0 || streamId > 0xef || start + 9 > 188) continue;
        if (this.videoPid !== pid) this.elementary = Buffer.alloc(0);
        this.videoPid = pid; start += 9 + packet[start + 8]!;
      }
      if (pid !== this.videoPid || start >= 188) continue;
      this.elementary = Buffer.concat([this.elementary, packet.subarray(start)]);
      // NAL parsing across TS/PES boundaries; retain only one bounded tail.
      let first = this.elementary.indexOf(Buffer.from([0, 0, 1]));
      while (first >= 0) {
        const next = this.elementary.indexOf(Buffer.from([0, 0, 1]), first + 3);
        if (next < 0) { this.elementary = this.elementary.subarray(first); break; }
        if ((this.elementary[first + 3]! & 31) === 7) {
          const format = parseSps(this.elementary.subarray(first + 3, next));
          if (format) this.video = format;
        }
        first = next;
      }
      if (this.elementary.length > 4096) this.elementary = Buffer.from(this.elementary.subarray(-4));
    }
    this.ts = Buffer.from(this.ts.subarray(offset));
  }
  snapshot(now = performance.now()) {
    const elapsed = Math.max(0, now - this.lastSampleAt);
    const receivedKbps = elapsed ? Math.round((this.bytes - this.lastSampleBytes) * 8 / elapsed) : 0;
    this.lastSampleAt = now; this.lastSampleBytes = this.bytes;
    const mediaMs = this.firstMediaAt === undefined ? 0 : Math.max(0, now - this.firstMediaAt);
    return { actualVideo: this.video ?? 'unknown', receivedKbps, averageKbps: mediaMs ? Math.round(this.bytes * 8 / mediaMs) : 0,
      totalBytes: this.bytes, elapsedSeconds: Math.round((now - this.startedAt) / 100) / 10,
      firstByteMs: this.firstMediaAt === undefined ? null : Math.round(this.firstMediaAt - this.startedAt),
      idleSeconds: this.lastMediaAt === undefined ? null : Math.round((now - this.lastMediaAt) / 100) / 10 };
  }
}
