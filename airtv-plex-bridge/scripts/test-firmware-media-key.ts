import {createHash,createDecipheriv,pbkdf2Sync} from 'node:crypto';
import {readCredentials} from '../src/private-files';
const data=Buffer.from(await Bun.file('.local/hotspot-relay-3/connection-0002-from-airtv.bin').arrayBuffer());
const wrapped=Buffer.from(data.subarray(61,125).toString('ascii'),'hex');
const password=Buffer.from((await readCredentials()).password);
function bytesToKey(pwd:Buffer,salt:Buffer){
 const parts:Buffer[]=[];let previous=Buffer.alloc(0);
 while(Buffer.concat(parts).length<32){
  let hash=createHash('sha1').update(previous).update(pwd).update(salt).digest();
  for(let i=1;i<1111;i++)hash=createHash('sha1').update(hash).digest();
  previous=hash;parts.push(hash);
 }
 return Buffer.concat(parts).subarray(16,32);
}
let bad=0;while(bad+188<=data.length&&data[bad]===0x47)bad+=188;
for(const sessionId of new Set([data.readUInt16BE(13),data.readUInt16LE(13)])){
 const salt=Buffer.alloc(8);salt.writeUInt16LE(sessionId);
 const key=pbkdf2Sync(password,salt,1313,16,'sha1');const iv=bytesToKey(password,salt);
 try{
  const dec=createDecipheriv('aes-128-cbc',key,iv);const mediaKey=Buffer.concat([dec.update(wrapped),dec.final()]);
  if(mediaKey.length!==16)continue;
  for(const algorithm of ['aes-128-cbc','aes-128-ecb']){
   const dataIv=Buffer.alloc(16);dataIv.writeUInt16BE(sessionId);
   const d=createDecipheriv(algorithm,mediaKey,algorithm.endsWith('ecb')?null:dataIv);d.setAutoPadding(false);
   const plain=Buffer.concat([d.update(data.subarray(bad,bad+8192)),d.final()]);
   let score=0;for(let p=0;p<plain.length;p+=188)if(plain[p]===0x47)score++;
   console.log({unwrapped:true,sessionId,algorithm,validTsPackets:score,expectedPackets:Math.ceil(plain.length/188)});
  }
 }catch{console.log({sessionId,unwrapped:false})}
}
