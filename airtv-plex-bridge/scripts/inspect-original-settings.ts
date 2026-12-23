import {AirTvSession} from '../src/airtv/session';
import {channelSelection,encoderParameters} from '../src/airtv/tuner';
import {readCredentials} from '../src/private-files';
import net from 'node:net';
const session=await AirTvSession.connect('192.168.10.58',await readCredentials());
const capture=JSON.parse(await Bun.file('.local/native-capture-decoded.json').text());
const caps=Buffer.from(capture.find((r:any)=>r.direction==='sent'&&r.header.opcode===0xa6).hex,'hex');
const encoder=Buffer.from(capture.find((r:any)=>r.direction==='sent'&&r.header.opcode===0xb5).hex,'hex');
try{
 for(const [opcode,payload]of [[0x7e,channelSelection('2.1')],[0xa6,caps],[0xb5,encoder]]as const){const r=await session.command(opcode,payload);console.log({opcode:opcode.toString(16),status:r.header.status,payloadBytes:r.payload.length,result:r.payload.length>=4?r.payload.readUInt32LE(0):null})}
 const s=net.createConnection({host:'192.168.10.58',port:5401});
 await new Promise<void>(resolve=>{const t=setTimeout(()=>{s.destroy();resolve()},5000);s.once('connect',()=>s.write(`GET /stream.asf HTTP/1.1\r\nAccept: */*\r\nPragma: Sling-Connection-Type=Stream, Session-Id=${session.sessionId}\r\n\r\n`));s.on('data',b=>console.log('Received',b.length));s.on('error',e=>console.log('Stream error',e.message));s.on('end',()=>console.log('Stream FIN'));s.on('close',()=>{clearTimeout(t);resolve()})});
}finally{await session.command(0x7e,channelSelection('2.1',3)).catch(e=>console.log('Stop',e.message));await session.close().catch(e=>console.log('Logout',e.message))}
