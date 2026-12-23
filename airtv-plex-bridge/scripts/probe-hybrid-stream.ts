import { AirTvSession } from '../src/airtv/session';
import { channelSelection } from '../src/airtv/tuner';
import { readCredentials } from '../src/private-files';
const session=await AirTvSession.connect('192.168.10.58',await readCredentials());
try {
 await session.command(0x7e,channelSelection('2.1'));
 const child=Bun.spawn(['python','-u','firmware-research/probe-austin-stream.py',String(session.sessionId)],{cwd:'..',stdout:'inherit',stderr:'inherit'});
 const heartbeat=setInterval(()=>session.keepalive(),3000);
 try {await child.exited}finally{clearInterval(heartbeat)}
}finally {
 await session.command(0x7e,channelSelection('2.1',3)).catch(e=>console.log('Native stop:',String(e)));
 await session.close();console.log('Native inspection session closed');
}
