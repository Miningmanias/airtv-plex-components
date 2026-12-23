from pathlib import Path
import urllib.request,json,hashlib,zipfile,time
root=Path('firmware-research/tools');root.mkdir(exist_ok=True)
r=json.load(urllib.request.urlopen('https://api.github.com/repos/NationalSecurityAgency/ghidra/releases/latest',timeout=15));a=next(x for x in r['assets']if x['name'].endswith('.zip'));target=root/a['name'];h=hashlib.sha256();total=0;last=0
with urllib.request.urlopen(a['browser_download_url'],timeout=30)as response,target.open('wb')as out:
 while chunk:=response.read(4194304):
  total+=len(chunk)
  if total>650000000:raise ValueError('Ghidra archive exceeds cap')
  out.write(chunk);h.update(chunk)
  if total-last>=100000000:print('Ghidra archive MiB',round(total/1048576),flush=True);last=total
if total!=a['size']:raise ValueError('Archive size mismatch')
if a.get('digest') and a['digest']!='sha256:'+h.hexdigest():raise ValueError('Archive digest mismatch')
(root/'ghidra-provenance.json').write_text(json.dumps({'tag':r['tag_name'],'source':a['browser_download_url'],'bytes':total,'sha256':h.hexdigest(),'publisherDigest':a.get('digest')},indent=2))
with zipfile.ZipFile(target)as z:
 for n in z.namelist():
  path=(root/n).resolve()
  if not path.is_relative_to(root.resolve()):raise ValueError('Unsafe archive member')
 z.extractall(root)
 print('Ghidra extracted; ARC processors:',[n for n in z.namelist()if n.endswith('.ldefs')and '/ARC/'in n],flush=True)
