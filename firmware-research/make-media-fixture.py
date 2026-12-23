import ctypes as C,hashlib,json,subprocess
from pathlib import Path
lib=C.CDLL('libcrypto.so.3');lib.EVP_aes_128_cbc.restype=C.c_void_p;lib.EVP_sha1.restype=C.c_void_p
lib.EVP_BytesToKey.argtypes=[C.c_void_p,C.c_void_p,C.c_void_p,C.c_void_p,C.c_int,C.c_int,C.c_void_p,C.c_void_p]
password=b'AirTV fixture';sid=0x1234;salt=sid.to_bytes(2,'little')+b'\0'*6;key=C.create_string_buffer(16);iv=C.create_string_buffer(16)
assert lib.EVP_BytesToKey(lib.EVP_aes_128_cbc(),lib.EVP_sha1(),salt,password,len(password),1111,key,iv)==16
wrapping=hashlib.pbkdf2_hmac('sha1',password,salt,1313,16);media=bytes(range(16))
def enc(data,key,iv):return subprocess.run(['openssl','enc','-aes-128-cbc','-K',key.hex(),'-iv',iv.hex()],input=data,capture_output=True,check=True).stdout
wrapped=enc(media,wrapping,iv.raw);plain=b''.join(bytes([0x47,0x40,0x01,0x10+i])+bytes([i+17])*184 for i in range(5));cipher=enc(plain,media,sid.to_bytes(2,'big')+b'\0'*14)
Path(__file__).resolve().parents[1].joinpath('airtv-plex-bridge/test/media-fixture.json').write_text(json.dumps({'provenance':'OpenSSL EVP_BytesToKey and openssl enc, synthetic non-secret fixture','password':password.decode(),'sessionId':sid,'mediaKey':media.hex(),'wrappedKey':wrapped.hex(),'plain':plain.hex(),'cipher':cipher.hex(),'rotatedWrappedKey':enc(bytes(range(16,32)),wrapping,iv.raw).hex(),'rotatedCipher':enc(plain,bytes(range(16,32)),sid.to_bytes(2,'big')+b'\0'*14).hex()},indent=2))
