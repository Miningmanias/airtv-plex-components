import {NativeMediaDecoder} from '../src/airtv/media';
import {readCredentials} from '../src/private-files';
const [source,target]=process.argv.slice(2);if(!source||!target)throw new Error('Pass input and output paths');
const awaitFile=await Bun.file(source).arrayBuffer();
const d=new NativeMediaDecoder((await readCredentials()).password);const chunks:Buffer[]=[];
d.on('data',b=>chunks.push(Buffer.from(b)));
await new Promise<void>((resolve,reject)=>{d.once('error',reject);d.write(Buffer.from(awaitFile),error=>error?reject(error):resolve())});

// These diagnostic captures deliberately stop mid-block. Retain complete blocks only.
const bytes=Buffer.concat(chunks);await Bun.write(target,bytes);console.log({source,...d.stats});d.destroy();
