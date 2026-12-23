import {openTuner} from '../../release/airtv-portainer-ds425/source/src/airtv/tuner';
import {readCredentials} from '../src/private-files';
const tuner=await openTuner({host:'192.168.10.58',credentials:await readCredentials()},'2.1');
let bytes=0;const chunks:Buffer[]=[];
await new Promise<void>(resolve=>{const timer=setTimeout(resolve,6000);tuner.stream.on('data',b=>{bytes+=b.length;chunks.push(Buffer.from(b))});tuner.stream.once('close',()=>{clearTimeout(timer);resolve()});tuner.stream.resume()});
await tuner.close().catch(e=>console.log('Cleanup',e.message));console.log({bytes});
if(bytes)await Bun.write('.local/native-after-http-research.ts',Buffer.concat(chunks));
