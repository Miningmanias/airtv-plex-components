from pathlib import Path
import json,urllib.request,concurrent.futures,hashlib,zlib
root=Path('firmware-research/vendor-rooster-3.5.164');root.mkdir(exist_ok=True)
raw=json.loads(Path('firmware-research/roosterCbfu-version-3.5.164.json').read_text());config=json.loads(raw['payload'])['config'];items={**config['firmwareComponents'],**config['applications']}
def fetch(item):
 name,meta=item;url=meta['url']
 if not url.startswith('http://cbfu-prod.slingbox.com/Rooster/'):return {'name':name,'skipped':'placeholder URL in manifest'}
 target=root/url.rsplit('/',1)[-1]
 try:
  with urllib.request.urlopen(url,timeout=30)as r:
   data=r.read(32000001)
  if len(data)>32000000:raise ValueError('size cap')
  target.write_bytes(data)
  return {'name':name,'source':url,'file':str(target),'bytes':len(data),'expectedBytes':meta.get('size'),'sizeMatches':len(data)==meta.get('size'),'sha256':hashlib.sha256(data).hexdigest(),'crc32':zlib.crc32(data),'manifestCrc':meta.get('crc'),'prefix':data[:12].hex()}
 except Exception as e:return {'name':name,'source':url,'error':str(e)}
with concurrent.futures.ThreadPoolExecutor(max_workers=3)as pool:
 results=list(pool.map(fetch,items.items()))
for r in results:print(json.dumps(r),flush=True)
(root/'acquisition.json').write_text(json.dumps(results,indent=2))

