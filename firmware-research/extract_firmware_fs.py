"""Extract regular YAFFS files for static analysis; preserve links/devices as metadata only."""
from pathlib import Path,PurePosixPath
import runpy,json,hashlib,os
root=Path(__file__).resolve().parent
api=runpy.run_path(str(root/'yaffshiv/src/yaffshiv'))
source=root/'vendor-rooster-3.5.164/app-package/fw5.yaffs2';data=source.read_bytes()
# Vendor image has eight reserved bytes before the 16-byte YAFFS tags in OOB.
if data[2048:2056] != b'\xff'*8 or int.from_bytes(data[2056:2060],'little') != 0x1000:
 raise RuntimeError('Unexpected vendor OOB prefix/layout')
original_spare_init=api['YAFFSSpare'].__init__
def shifted_spare(self,spare,config):return original_spare_init(self,spare[8:]+b'\xff'*8,config)
api['YAFFSSpare'].__init__=shifted_spare
config=api['YAFFSConfig'](page_size=2048,spare_size=64,ecclayout=True,preserve_mode=False,preserve_owner=False)
fs=api['YAFFSExtractor'](data,config);count=fs.parse()
if count<10:raise RuntimeError(f'Only {count} objects parsed; investigate layout before extracting')
out=root/'vendor-rooster-3.5.164/extracted-appfs';out.mkdir(exist_ok=False)
manifest=[]
for ident,raw in fs.file_paths.items():
 entry=fs.file_entries[ident];name=os.fsdecode(raw);relative=PurePosixPath(name)
 if relative.is_absolute()or '..'in relative.parts:raise RuntimeError('Unsafe image path')
 dest=out.joinpath(*relative.parts)
 if not dest.resolve().is_relative_to(out.resolve()):raise RuntimeError('Image path escapes extraction root')
 kind=int(entry.yaffs_obj_type);record={'path':name,'kind':kind,'declaredBytes':entry.file_size}
 if kind==fs.YAFFS_OBJECT_TYPE_DIRECTORY:dest.mkdir(parents=True,exist_ok=True)
 elif kind==fs.YAFFS_OBJECT_TYPE_FILE:
  dest.parent.mkdir(parents=True,exist_ok=True);content=entry.file_data
  if len(content)!=entry.file_size:record['sizeMismatch']=len(content)
  dest.write_bytes(content);record['sha256']=hashlib.sha256(content).hexdigest()
 elif kind==fs.YAFFS_OBJECT_TYPE_SYMLINK:record['linkTarget']=os.fsdecode(entry.alias)
 elif kind==fs.YAFFS_OBJECT_TYPE_HARDLINK:record['linkedObject']=entry.equiv_id
 manifest.append(record)
(root/'vendor-rooster-3.5.164/filesystem-manifest.json').write_text(json.dumps(manifest,indent=2))
print(json.dumps({'objects':count,'regularFiles':sum(e['kind']==fs.YAFFS_OBJECT_TYPE_FILE for e in manifest),'pageSize':config.page_size,'spareSize':config.spare_size,'output':str(out)}))
