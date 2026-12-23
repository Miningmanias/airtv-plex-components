"""Owner-local Austin HTTP API; never prints device credentials or auth digests."""
import http.client,hashlib,json,secrets,pathlib,xml.etree.ElementTree as ET,urllib.parse
class Austin:
 def __init__(self):
  self.credentials=json.loads(pathlib.Path('airtv-plex-bridge/.local/credentials.json').read_text());self.session='';self.counter=0;self.links={}
 def request(self,method,path,body=b'',raw=False,port=5401,query=False):
  self.counter+=1;nonce=secrets.token_hex(8);c=self.credentials
  digest=hashlib.md5(f'{c["username"]}:{self.session}:{nonce}:{self.counter}:{c["password"]}'.encode()).hexdigest()
  headers={'Host':'192-168-10-58-ip.dishboxes.com:5401','Sling-Authorization':f'account={c["username"]}, counter={self.counter}, cnonce={nonce}, digest={digest}','Content-Type':'application/x-www-form-urlencoded; charset=UTF-8'}
  conn=http.client.HTTPConnection('192.168.10.58',port,timeout=4)
  try:
   target=path if raw else '/slingbox'+path
   if query:target+=('\u0026' if '?' in target else '?')+urllib.parse.urlencode({'account':c['username'],'counter':self.counter,'cnonce':nonce,'digest':digest})
   conn.request(method,target,body=body,headers=headers);response=conn.getresponse();data=response.read(4194305)
   if len(data)>4194304:raise ValueError('Response exceeds bounded read')
   return response.status,data
  finally:conn.close()
 def open(self):
  status,data=self.request('POST','',b'<client xmlns="http://www.slingbox.com"><description>Local AirTV research</description><client_capabilities><usb_mymedia_support>true</usb_mymedia_support></client_capabilities></client>')
  if status!=200:raise RuntimeError(f'Create status {status}')
  root=ET.fromstring(data);self.session=next(v for k,v in root.attrib.items()if k.endswith('href'))
  self.links={e.tag.split('}')[-1]:v for e in root for k,v in e.attrib.items()if k.endswith('href')};return self
 def close(self):
  if self.session:
   status,_=self.request('DELETE',self.session);self.session=''
   if status!=200:raise RuntimeError(f'Cleanup status {status}')
if __name__=='__main__':
 client=Austin().open()
 try:
  for name in ['caps','device','setup','streams']:
   status,data=client.request('GET',client.links[name]);pathlib.Path(f'airtv-plex-bridge/.local/austin-{name}.xml').write_bytes(data)
   print(name,'status',status,'bytes',len(data),flush=True)
   try:
    r=ET.fromstring(data)
    print('resources',[(e.tag.split('}')[-1],v)for e in r.iter()for k,v in e.attrib.items()if k.endswith('href')],flush=True)
    print('versions',{e.tag.split('}')[-1]:(e.text or '').strip()for e in r.iter()if e.tag.split('}')[-1]in ['firmware_version','firmware_date','hardware_version']},flush=True)
   except ET.ParseError:print('Non-XML response',flush=True)
 finally:client.close();print('Inspection session deleted',flush=True)
