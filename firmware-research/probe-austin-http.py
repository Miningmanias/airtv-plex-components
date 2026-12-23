import socket,json,secrets,hashlib,re,pathlib,xml.etree.ElementTree as ET
creds=json.loads(pathlib.Path('airtv-plex-bridge/.local/credentials.json').read_text())
def req(port,method,path,body=b'',session=''):
 nonce=secrets.token_hex(8);digest=hashlib.md5(f'{creds["username"]}:{session}:{nonce}:1:{creds["password"]}'.encode()).hexdigest()
 auth=f'account={creds["username"]}, counter=1, cnonce={nonce}, digest={digest}'
 wire=(f'{method} {path} HTTP/1.1\r\nHost: 192-168-10-58-ip.dishboxes.com:{port}\r\nSling-Authorization: {auth}\r\nContent-Type: application/x-www-form-urlencoded; charset=UTF-8\r\nContent-Length: {len(body)}\r\nConnection: close\r\n\r\n').encode()+body
 with socket.create_connection(('192.168.10.58',port),timeout=3)as s:
  s.settimeout(3);s.sendall(wire);chunks=[];size=0
  try:
   while (chunk:=s.recv(65536))and size<262144:chunks.append(chunk);size+=len(chunk)
  except socket.timeout:pass
  return b''.join(chunks)

if __name__=='__main__':
 # Clean up only the inspection session created in the immediately prior test.
 previous=pathlib.Path('airtv-plex-bridge/.local/austin-http-5401.bin').read_bytes()
 root=ET.fromstring(previous.partition(b'\r\n\r\n')[2]);old=next(v for k,v in root.attrib.items()if k.endswith('href'))
 cleanup=req(5401,'DELETE','/slingbox'+old,session=old);print('Prior inspection cleanup',cleanup.split(b'\r\n')[0][:80].decode('ascii','replace'))
 response=req(5401,'POST','/slingbox',b'<client xmlns="http://www.slingbox.com"><description>Local AirTV research</description><client_capabilities><usb_mymedia_support>true</usb_mymedia_support></client_capabilities></client>')
 pathlib.Path('airtv-plex-bridge/.local/austin-session.bin').write_bytes(response)
 root=ET.fromstring(response.partition(b'\r\n\r\n')[2]);session=next(v for k,v in root.attrib.items()if k.endswith('href'))
 try:
  for node in root:
   name=node.tag.split('}')[-1]
   if name not in ['caps','device','setup','avinputs','current_avinput','host_app']:continue
   href=next(v for k,v in node.attrib.items()if k.endswith('href'))
   data=req(5401,'GET','/slingbox'+href,session=session)
   pathlib.Path(f'airtv-plex-bridge/.local/austin-{name}.bin').write_bytes(data)
   print(name,'bytes',len(data),'status',data.split(b'\r\n')[0][:80].decode('ascii','replace'))
   try:
    payload=ET.fromstring(data.partition(b'\r\n\r\n')[2]);print('tags',[e.tag.split('}')[-1] for e in payload.iter()])
   except ET.ParseError:pass
 finally:
  data=req(5401,'DELETE','/slingbox'+session,session=session);print('Inspection cleanup',data.split(b'\r\n')[0][:80].decode('ascii','replace'))
