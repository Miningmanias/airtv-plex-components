"""Offline RC2/40 effective-key search for this owner's downloaded firmware.
RFC 2268 effective-key expansion; CUDA candidates are checked with OpenSSL and gzip.
"""
from pathlib import Path
import ctypes as C,struct,time,json,zlib,sys
from cuda_runtime import Cuda
PI=bytes.fromhex("""d978f9c419ddb5ed28e9fd794aa0d89d c67e37832b76538e624c6488448bfba2 179a59f587b34f1361456d8d09817d32 bd8f40eb86b77b0bf09521225c6b4e82 54d66593ce60b21c7356c014a78cf1dc 1275ca1f3bbee4d1423dd430a33cb626 6fbf0eda4669075727f21d9bbc944303 f811c7f690ef3ee706c3d52fc8661ed7 08e8eade8052eef784aa72ac354d6a2a 961ad2715a1549744b9fd05e0418a4ec c2e0416e0f51cbcc2491af50a1f47039 997c3a8523b8b47afc02365b25559731 2d5dfa98e38a92ae05df2910676cbac9 d300e6cfe19ea82c6316013f58e289a9 0d38341bab33ffb0bb480c5fb9b1cd2e c5f3db47e5a59c770aa62068fe7fc1ad""")
SOURCE=r"""
__constant__ unsigned int lookup[256]={TABLE};
#define ROR16(x,s) (((x)>>(s)|((x)<<(16-(s))))&65535)
extern "C" __global__ void search(unsigned long long start,unsigned long long count,unsigned long long cipher,unsigned long long iv,unsigned long long expected,unsigned long long mask,unsigned long long *found,unsigned int *nfound){
 __shared__ unsigned int pit[256];
 for(int j=threadIdx.x;j<256;j+=blockDim.x)pit[j]=lookup[j];__syncthreads();
 unsigned long long stride=(unsigned long long)gridDim.x*blockDim.x;
 for(unsigned long long idx=(unsigned long long)blockIdx.x*blockDim.x+threadIdx.x;idx<count;idx+=stride){
  unsigned long long value=start+idx;unsigned char L[128];unsigned int K[64];
  for(int i=0;i<5;i++)L[123+i]=(value>>(i*8))&255;
  for(int i=122;i>=0;i--)L[i]=pit[L[i+1]^L[i+5]];
  for(int i=0;i<64;i++)K[i]=L[2*i]|((unsigned int)L[2*i+1]<<8);
  unsigned int a=cipher&65535,b=(cipher>>16)&65535,c=(cipher>>32)&65535,d=(cipher>>48)&65535;
  int j=63;
  for(int round=15;round>=0;round--){
   if(round==10||round==4){d=(d-K[c&63])&65535;c=(c-K[b&63])&65535;b=(b-K[a&63])&65535;a=(a-K[d&63])&65535;}
   d=ROR16(d,5);d=(d-K[j--]-(c&b)-((~c)&a))&65535;
   c=ROR16(c,3);c=(c-K[j--]-(b&a)-((~b)&d))&65535;
   b=ROR16(b,2);b=(b-K[j--]-(a&d)-((~a)&c))&65535;
   a=ROR16(a,1);a=(a-K[j--]-(d&c)-((~d)&b))&65535;
  }
  unsigned long long plain=((unsigned long long)a|((unsigned long long)b<<16)|((unsigned long long)c<<32)|((unsigned long long)d<<48))^iv;
  if((plain&mask)==expected || (mask==0xe0ffffffULL && (((plain&0xffff00000000ffffULL)==0x0906000000008430ULL) || plain==0x8648862a09068030ULL || ((plain&0xffffff000000ffffULL)==0x2a09060000008330ULL)))){unsigned int pos=atomicAdd(nfound,1);if(pos<4096)found[pos]=value;}
 }
}
""".replace('TABLE',','.join(map(str,PI)))

def expand(value):
 l=bytearray(128);l[123:]=value.to_bytes(5,'little')
 for i in range(122,-1,-1):l[i]=PI[l[i+1]^l[i+5]]
 return (C.c_uint*64)(*struct.unpack('<64H',l))
crypto=C.CDLL('libcrypto.so.3')
crypto.RC2_cbc_encrypt.argtypes=[C.c_void_p,C.c_void_p,C.c_long,C.c_void_p,C.c_void_p,C.c_int]
def crypt(data,key,iv,encrypt=False):
 source=C.create_string_buffer(data);out=C.create_string_buffer(len(data));ivbuf=C.create_string_buffer(iv)
 crypto.RC2_cbc_encrypt(source,out,len(data),C.byref(key),ivbuf,int(encrypt));return out.raw

def tlv(data,pos=0):
 tag=data[pos];pos+=1;n=data[pos];pos+=1
 if n&128:k=n&127;n=int.from_bytes(data[pos:pos+k],'big');pos+=k
 return tag,data[pos:pos+n],pos+n

def children(data):
 out=[];pos=0
 while pos<len(data):
  t,b,pos=tlv(data,pos);out.append((t,b))
 return out

def load_image(path):
 _,top,_=tlv(path.read_bytes());outer=children(top);envelope=children(children(outer[1][1])[0][1]);info=children(envelope[2][1]);algorithm=children(info[1][1]);params=children(algorithm[1][1]);version=int.from_bytes(params[0][1],'big')
 if version!=160:raise ValueError('This search only supports parameter version 160 / RC2-40')
 return info[2][1],params[1][1]

if __name__=='__main__':
 root=Path(__file__).resolve().parent
 cuda=Cuda(SOURCE);found=cuda.allocate(4096*8);nfound=cuda.allocate(4)
 def search(start,count,data,iv,expected,mask):
  cuda.put(nfound,b'\0'*4)
  args=[C.c_uint64(v)for v in [start,count,int.from_bytes(data[:8],'little'),int.from_bytes(iv,'little'),expected,mask]]+[found,nfound]
  cuda.launch(args);n=int.from_bytes(cuda.get(nfound,4),'little')
  if n>4096:raise RuntimeError('Candidate overflow')
  return list(struct.unpack('<'+'Q'*n,cuda.get(found,n*8)))if n else []
 try:
  # Independent OpenSSL cipher implementation verifies our GPU inverse and schedule.
  target=1234567;key=expand(target);iv=bytes.fromhex('0123456789abcdef');plain=b'AirTV RC';data=crypt(plain,key,iv,True)
  assert crypt(data,key,iv)==plain
  begin=time.monotonic();hits=search(0,1<<21,data,iv,int.from_bytes(plain,'little'),(1<<64)-1);elapsed=time.monotonic()-begin
  assert hits==[target],f'GPU self-test failed: {hits}'
  rate=(1<<21)/elapsed;print(json.dumps({'selfTest':'OpenSSL known plaintext recovered','keysPerSecond':round(rate),'full40BitHours':round((1<<40)/rate/3600,2)}),flush=True)
  if '--run'not in sys.argv:sys.exit(0)
  image=root/'vendor-rooster-3.5.164/app-package/fw5.yaffs2.gz.smime';cipher,iv=load_image(image)
  checkpoint=root/'rc2-search-progress.json';start=json.loads(checkpoint.read_text())['next']if checkpoint.exists()else 0
  begin=time.monotonic();last=begin
  while start<(1<<40):
   size=min(1<<23,(1<<40)-start)
   for candidate in search(start,size,cipher,iv,0x00088b1f,0xe0ffffff):
    expanded=expand(candidate);test=crypt(cipher[:65536],expanded,iv)
    if test.startswith(b'0') and bytes.fromhex('06092a864886f70d010702') in test[:32]:
     complete=crypt(cipher,expanded,iv);pad=complete[-1]
     if not 1<=pad<=8 or complete[-pad:]!=bytes([pad])*pad:continue
     complete=complete[:-pad];out=root/'vendor-rooster-3.5.164/app-package/decrypted-content.der';out.write_bytes(complete)
     (root/'vendor-rooster-3.5.164/app-package/recovered-effective-key.json').write_text(json.dumps({'effectiveKey':candidate,'format':'RFC2268 L123..127 little endian'}))
     print(json.dumps({'recovered':True,'contentType':'PKCS7 signedData','bytes':len(complete)}),flush=True);sys.exit(0)
    try:
     dec=zlib.decompressobj(31);prefix=dec.decompress(test,1048576)
     if len(prefix)<1024:continue
     complete=crypt(cipher,expanded,iv);pad=complete[-1];complete=complete[:-pad];decoded=zlib.decompress(complete,31)
     out=root/'vendor-rooster-3.5.164/app-package/fw5.yaffs2';out.write_bytes(decoded)
     (root/'vendor-rooster-3.5.164/app-package/recovered-effective-key.json').write_text(json.dumps({'effectiveKey':candidate,'format':'RFC2268 L123..127 little endian'}))
     print(json.dumps({'recovered':True,'filesystemBytes':len(decoded),'gzipCrcVerified':True}),flush=True);sys.exit(0)
    except zlib.error:pass
   start+=size;now=time.monotonic()
   if now-last>=20:
    checkpoint.write_text(json.dumps({'next':start,'total':1<<40,'percent':100*start/(1<<40),'elapsedSecondsThisRun':now-begin}));print(json.dumps({'progressPercent':round(100*start/(1<<40),4),'elapsedSeconds':round(now-begin)}),flush=True);last=now
  checkpoint.write_text(json.dumps({'next':start,'total':1<<40,'exhausted':True}));print('No valid gzip image found in full effective keyspace',flush=True)
 finally:cuda.close()
