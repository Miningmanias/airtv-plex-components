import {expect,test} from 'bun:test';
import {NativeMediaDecoder,unwrapMediaKey} from '../src/airtv/media';
import fixture from './media-fixture.json';
const plain=Buffer.from(fixture.plain,'hex');
const cipher=Buffer.from(fixture.cipher,'hex');
function marker(mode:number,length:number,key=fixture.wrappedKey){
 const packet=Buffer.alloc(188);Buffer.from('471fff302907','hex').copy(packet);
 packet.writeUInt16BE(fixture.sessionId,13);packet[15]=mode;packet.writeUInt32BE(length,16);Buffer.from(key).copy(packet,61);
 return packet;
}
async function decode(chunks:Buffer[],password=fixture.password,sid=fixture.sessionId){
 const d=new NativeMediaDecoder(password,sid);const parts:Buffer[]=[];
 const result=(async()=>{for await(const b of d)parts.push(b);return {bytes:Buffer.concat(parts),stats:d.stats}})();
 for(const chunk of chunks)d.write(chunk);d.end();return result;
}
test('firmware key derivation matches independent OpenSSL vector',()=>{
 expect(unwrapMediaKey(Buffer.from(fixture.wrappedKey,'hex'),fixture.password,fixture.sessionId)).toEqual(Buffer.from(fixture.mediaKey,'hex'));
 expect(()=>unwrapMediaKey(Buffer.from(fixture.wrappedKey,'hex'),'wrong password',fixture.sessionId)).toThrow('authentication');
});
test('fragmented native clear/encrypted blocks produce complete plain TS',async()=>{
 const raw=Buffer.concat([plain,marker(0,plain.length),plain,marker(2,cipher.length),cipher,marker(0,plain.length),plain]);
 const chunks=Array.from(raw,b=>Buffer.from([b]));const result=await decode(chunks);
 expect(result.bytes).toEqual(Buffer.concat([plain,plain,plain,plain]));
 expect(result.stats.encryptedBlocks).toBe(1);expect(result.stats.clearBlocks).toBe(2);expect(result.stats.metadataPackets).toBe(3);
});
test('media key rotation is applied before the next encrypted block',async()=>{
 const rotated=Buffer.from(fixture.rotatedCipher,'hex');const result=await decode([marker(2,cipher.length),cipher,marker(2,rotated.length,fixture.rotatedWrappedKey),rotated]);
 expect(result.bytes).toEqual(Buffer.concat([plain,plain]));expect(result.stats.encryptedBlocks).toBe(2);
});
test('plain TS without metadata remains supported',async()=>{expect((await decode([plain.subarray(0,13),plain.subarray(13)])).bytes).toEqual(plain)});
test('malformed, wrong-session, and truncated streams fail explicitly',async()=>{
 await expect(decode([marker(3,cipher.length),cipher])).rejects.toThrow('Unsupported');
 await expect(decode([marker(2,16*1024*1024+16)])).rejects.toThrow('length');
 await expect(decode([marker(2,cipher.length),cipher.subarray(0,-1)])).rejects.toThrow('ended inside');
 await expect(decode([marker(2,cipher.length),cipher],fixture.password,fixture.sessionId+1)).rejects.toThrow('session mismatch');
 const broken=Buffer.from(plain);broken[188]=0;
 await expect(decode([marker(0,broken.length),broken])).rejects.toThrow('sync mismatch');
});
