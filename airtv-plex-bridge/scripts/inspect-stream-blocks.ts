import { createDecipheriv, createHash } from 'node:crypto';
import { readCredentials } from '../src/private-files';
import { NativeFrameDecoder } from '../src/airtv/native';
import { INITIAL_KEY, tea, type TeaKey } from '../src/airtv/tea';
import { deriveSessionKey } from '../src/airtv/session-key';

const root = '.local/hotspot-relay-3';
let to = Buffer.from(await Bun.file(`${root}/connection-0001-to-airtv.bin`).arrayBuffer());
to = to.subarray(to.indexOf('\r\n\r\n') + 4);
const sent = new NativeFrameDecoder().push(to);
const received = new NativeFrameDecoder().push(Buffer.from(await Bun.file(`${root}/connection-0001-from-airtv.bin`).arrayBuffer()));
const exchange = sent.find(f => f.header.opcode === 0xc6)!;
const reply = received.find(f => f.header.opcode === 0xc6)!;
const random = tea(exchange.wire.subarray(32), INITIAL_KEY, true).subarray(4, 20);
const challenge = tea(reply.wire.subarray(32), INITIAL_KEY, true).subarray(0, 16);
const session = deriveSessionKey(reply.header.sessionId, random, challenge);
const words = (k: TeaKey) => { const b = Buffer.alloc(16); k.forEach((w,i) => b.writeUInt32LE(w,i*4)); return b; };
const parameters = sent.filter(f => f.header.opcode === 0xb5).map(f => tea(f.wire.subarray(32), session, true));
const sessionBE = Buffer.alloc(16); session.forEach((w,i)=>sessionBE.writeUInt32BE(w,i*4));
const keys = [['initial', words(INITIAL_KEY)], ['session', words(session)], ['session-be',sessionBE],
  ['control-random',random],['control-challenge',challenge],
  ...parameters.flatMap((p,i) => [
    [`media-seed-${i}`, p.subarray(44,60)],
    [`media-derived-${i}`,words(deriveSessionKey(reply.header.sessionId,p.subarray(44,60),challenge))],
    [`media-zero-derived-${i}`,words(deriveSessionKey(reply.header.sessionId,p.subarray(44,60),Buffer.alloc(16)))],
    [`media-wrapped-${i}`,tea(p.subarray(44,60),session)],
    [`media-unwrapped-${i}`,tea(p.subarray(44,60),session,true)],
  ])] as [string,Buffer][];
const credential = await readCredentials();
const password = Buffer.from(credential.password);
if (password.length === 16) keys.push(['known-device-credential', password]);
keys.push(['credential-md5',createHash('md5').update(password).digest()]);
keys.push(['credential-utf16-md5',createHash('md5').update(Buffer.from(credential.password,'utf16le')).digest()]);
for (const f of received.filter(f=>[0x3eb,0x3ed,0x3ef].includes(f.header.opcode))) {
  const payload = tea(f.wire.subarray(32),session,true);
  for(let off=0;off+16<=payload.length;off+=4) {
    const candidate=payload.subarray(off,off+16);
    if(candidate.some(v=>v!==0)) keys.push([`reply-${f.header.opcode.toString(16)}-${off}`,candidate]);
  }
}
for (const [name,key] of [...keys]) {
  keys.push([`${name}-swap32`, Buffer.from(key).swap32()]);
  keys.push([`${name}-reverse`, Buffer.from(key).reverse()]);
}
for (const [i,p] of parameters.entries()) {
  const seed=p.subarray(44,60);
  keys.push([`seed-md5-${i}`,createHash('md5').update(seed).digest()]);
  keys.push([`seed-sha256-${i}`,createHash('sha256').update(seed).digest().subarray(0,16)]);
  const mixed=Buffer.from(seed);const control=words(session);
  for(let j=0;j<16;j++)mixed[j]=mixed[j]! ^ control[j]!;
  keys.push([`seed-xor-control-${i}`,mixed]);
}
// Owner-authorized capture: test known local account/key material without logging values.
const decoded = JSON.parse(await Bun.file('.local/native-capture-decoded.json').text());
for (const row of decoded) {
  if (row.direction !== 'sent' || row.header.opcode !== 0x3ea) continue;
  const text = Buffer.from(row.hex, 'hex').toString('utf8');
  const body = text.split('\r\n\r\n')[1]?.replace(/\0+$/, '');
  if (!body) continue;
  for (const [name,value] of new URLSearchParams(body)) {
    if (!['user_account','oauth_token','oauth_token_secret','user_guid','consumer_key','consumer_secret'].includes(name)) continue;
    const raw = Buffer.from(value);
    keys.push([`account-${name}-md5`,createHash('md5').update(raw).digest()]);
    keys.push([`account-${name}-sha256`,createHash('sha256').update(raw).digest().subarray(0,16)]);
    for(let off=0;off+16<=raw.length;off+=4) keys.push([`account-${name}-${off}`,raw.subarray(off,off+16)]);
    const bin=Buffer.from(value,'base64');
    for(let off=0;off+16<=bin.length;off+=4) keys.push([`account-${name}-b64-${off}`,bin.subarray(off,off+16)]);
  }
}
const media = Buffer.from(await Bun.file(`${root}/connection-0002-from-airtv.bin`).arrayBuffer());
for(let off=0;off+16<=188;off++)keys.push([`metadata-${off}`,media.subarray(off,off+16)]);
const encodedMediaKey=media.subarray(61,125).toString('ascii');
const metadataKey=Buffer.from(encodedMediaKey,'hex');
keys.push(['metadata-hex-first',metadataKey.subarray(0,16)]);
keys.push(['metadata-hex-last',metadataKey.subarray(16,32)]);
let bad = 0;
while (bad + 188 <= media.length && media[bad] === 0x47) bad += 188;
console.log({ firstNonTsOffset: bad, previousPacketHeader: media.subarray(bad-188,bad-184).toString('hex') });
function score(data: Buffer) {
  let best = 0;
  for (let off=0;off<188;off++) { let count=0; for(let j=off;j<data.length;j+=188) if(data[j]===0x47) count++; best=Math.max(best,count); }
  return best;
}
for (const [label,key] of keys) for (const offset of [0,4,8,16,32]) {
  const input = media.subarray(bad+offset,bad+offset+8192);
  const teaKey = [key.readUInt32LE(0),key.readUInt32LE(4),key.readUInt32LE(8),key.readUInt32LE(12)] as TeaKey;
  const plain = tea(input.subarray(0, input.length & ~7),teaKey,true);
  if(score(plain)>12) console.log({ algorithm:'TEA',keySource:label,offset,tsHeaders:score(plain) });
  const cbc = Buffer.from(plain);
  for(let i=8;i<cbc.length;i++) cbc[i] = cbc[i]! ^ input[i-8]!;
  if(score(cbc)>12) console.log({ algorithm:'TEA-CBC',keySource:label,offset,tsHeaders:score(cbc) });
  for (const algorithm of ['aes-128-ecb','aes-128-cbc','aes-128-ctr']) {
    const decipher = createDecipheriv(algorithm,key,algorithm==='aes-128-ecb'?null:Buffer.alloc(16));
    decipher.setAutoPadding(false);
    const plain = Buffer.concat([decipher.update(input),decipher.final()]);
    if(score(plain)>12) console.log({algorithm,keySource:label,offset,tsHeaders:score(plain)});
  }
}
const wideKeys: [string,Buffer][] = [
  ['control-random-challenge',Buffer.concat([random,challenge])],
  ['control-challenge-random',Buffer.concat([challenge,random])],
  ['credential-sha256',createHash('sha256').update(password).digest()],
  ['metadata-hex-full',metadataKey],
];
for(const [i,p] of parameters.entries()) {
  const seed=p.subarray(44,60);
  wideKeys.push([`control-seed-${i}`,Buffer.concat([words(session),seed])]);
  wideKeys.push([`seed-control-${i}`,Buffer.concat([seed,words(session)])]);
  wideKeys.push([`seed-sha256-${i}`,createHash('sha256').update(seed).digest()]);
}
for(const [name,key] of keys.slice(0,8))wideKeys.push([`${name}-repeat`,Buffer.concat([key,key])]);
for(const [label,key] of wideKeys)for(const offset of [0,4,8,16,32])for(const algorithm of ['aes-256-cbc','aes-256-ecb']) {
  const input=media.subarray(bad+offset,bad+offset+8192);
  const decipher=createDecipheriv(algorithm,key,algorithm.endsWith('ecb')?null:Buffer.alloc(16));
  decipher.setAutoPadding(false);
  const plain=Buffer.concat([decipher.update(input),decipher.final()]);
  if(score(plain)>12)console.log({algorithm,keySource:label,offset,tsHeaders:score(plain)});
}

for(const [label,key] of keys.slice(-2))for(const iv of [metadataKey.subarray(0,16),metadataKey.subarray(16,32)]) {
 const input=media.subarray(bad,bad+8192);
 const dec=createDecipheriv('aes-128-cbc',key,iv);dec.setAutoPadding(false);
 const plain=Buffer.concat([dec.update(input),dec.final()]);
 if(score(plain)>12)console.log({algorithm:'aes-128-cbc-metadata-iv',keySource:label,tsHeaders:score(plain)});
}

const wrappingKeys=keys.filter(([name])=>/^(session|control-|media-|initial|known-device|credential)/.test(name));
for(const [label,key] of wrappingKeys) {
 const tk=[key.readUInt32LE(0),key.readUInt32LE(4),key.readUInt32LE(8),key.readUInt32LE(12)] as TeaKey;
 const candidates:[string,Buffer][]=[['tea',tea(metadataKey,tk,true)]];
 for(const algorithm of ['aes-128-ecb','aes-128-cbc'])try {
  const d=createDecipheriv(algorithm,key,algorithm.endsWith('ecb')?null:Buffer.alloc(16));d.setAutoPadding(false);
  candidates.push([algorithm,Buffer.concat([d.update(metadataKey),d.final()])]);
 }catch{}
 for(const [unwrap,material] of candidates)for(const offset of [0,16])for(const algorithm of ['aes-128-cbc','aes-128-ecb']) {
  const d=createDecipheriv(algorithm,material.subarray(offset,offset+16),algorithm.endsWith('ecb')?null:Buffer.alloc(16));d.setAutoPadding(false);
  const plain=Buffer.concat([d.update(media.subarray(bad,bad+8192)),d.final()]);
  if(score(plain)>12)console.log({algorithm,unwrap,keySource:label,half:offset,tsHeaders:score(plain)});
 }
}
