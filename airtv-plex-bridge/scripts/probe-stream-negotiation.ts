import net from 'node:net';
import { AirTvSession } from '../src/airtv/session';
import { channelSelection, encoderParameters } from '../src/airtv/tuner';
import { readCredentials } from '../src/private-files';

const credentials=await readCredentials();
const results=[];
for(const cipher of [0x00000020,0x00002000,0x01000020,0x01012020,0x01002020]) {
 const session=await AirTvSession.connect('192.168.10.58',credentials);
 let socket:net.Socket|undefined;let heartbeat:ReturnType<typeof setInterval>|undefined;
 try {
  await session.command(0x7e,channelSelection('2.1'));
  const caps=Buffer.alloc(96);Buffer.from('cf0f000014000800401f200001003c000000bd00000000000400100060000600','hex').copy(caps);
  await session.command(0xa6,caps);
  const parameters=encoderParameters(12,1000);parameters.writeUInt32LE(cipher,60);
  await session.command(0xb5,parameters);
  const chunks:Buffer[]=[];
  socket=net.createConnection({host:'192.168.10.58',port:5401});
  heartbeat=setInterval(()=>session.keepalive(),3000);
  const streamSocket=socket;
  await new Promise<void>((resolve,reject)=>{
   const timer=setTimeout(resolve,6500);
   streamSocket.once('connect',()=>streamSocket.write(`GET /stream.asf HTTP/1.1\r\nAccept: */*\r\nPragma: Sling-Connection-Type=Stream, Session-Id=${session.sessionId}\r\n\r\n`));
   streamSocket.on('data',b=>chunks.push(Buffer.from(b)));
   streamSocket.once('error',e=>{clearTimeout(timer);reject(e)});
  });
  const media=Buffer.concat(chunks);const markers=[];
  for(let p=0;p+188<media.length;p++)if(media[p]===0x47&&media[p+1]===0x1f&&media[p+2]===0xff&&media[p+3]===0x30&&media[p+4]===41)markers.push({offset:p,cipher:media[p+15],bytes:media.readUInt32BE(p+16)});
  const result={parameter:cipher.toString(16),bytes:media.length,blocks:markers.length,encrypted:markers.filter(m=>m.cipher!==0).length};
  results.push(result);console.log(result);
  await Bun.write(`.local/cipher-probe-${cipher.toString(16)}.ts`,media);
 } catch(e) {const result={parameter:cipher.toString(16),error:String(e)};results.push(result);console.log(result)}
 finally {if(heartbeat)clearInterval(heartbeat);await session.command(0x7e,channelSelection('2.1',3)).catch(()=>{});socket?.destroy();await session.close()}
}
await Bun.write('.local/cipher-probes.json',JSON.stringify(results,null,2));
