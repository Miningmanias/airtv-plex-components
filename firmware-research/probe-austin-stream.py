from austin_local import Austin
from pathlib import Path
import xml.etree.ElementTree as ET,json,datetime
import sys
client=Austin()
if len(sys.argv)>1:
 client.session='/'+sys.argv[1];client.links={'streams':client.session+'/streams'}
else:client.open()
try:
 params=b'<streaming xmlns="http://www.slingbox.com"><lebowski_profile>3</lebowski_profile><video><codec>H264</codec><profile>high</profile><level>4</level><resolution>1280x720</resolution><iframeinterval>1</iframeinterval><videomode>normal</videomode><forceiframe>no</forceiframe><prefiltering>yes</prefiltering><smoothness>1</smoothness><bitrate><min>2000</min><max>8000</max><start>4000</start></bitrate><framerate><min>1</min><max>30</max></framerate></video><encryption>none</encryption><audio><codec>AAC</codec><mode>stereo</mode><sampling>32</sampling><bitrate><min>32</min><max>96</max></bitrate></audio><hls_params><playlist_size>5</playlist_size><segment_duration>2</segment_duration><default_vid_bitrate>4000</default_vid_bitrate><max_start_bitrate>8000</max_start_bitrate><is_pipeline_enabled>false</is_pipeline_enabled><hls_mode>native</hls_mode><discontinuity_capability><resolution>yes</resolution></discontinuity_capability></hls_params></streaming>'
 status,data=client.request('POST',client.links['streams'],params)
 Path('airtv-plex-bridge/.local/austin-stream-init.xml').write_bytes(data)
 print('Stream init',status,'bytes',len(data),flush=True)
 try:
  root=ET.fromstring(data);print('Response resources',[(e.tag.split('}')[-1],dict(e.attrib),(e.text or '').strip()[:100])for e in root.iter()],flush=True)
 except ET.ParseError:print('Result shape',list(json.loads(data)),flush=True)
 status,data=client.request('PUT',client.session+'/avinputs/0/channels/current',json.dumps({'action':'explicit','number':'2.1'}).encode());print('Tune result',status,'bytes',len(data),'success',b'\"success\"' in data,flush=True)
 Path('airtv-plex-bridge/.local/austin-channel.json').write_bytes(data)
 stamp=datetime.datetime.now(datetime.timezone.utc).isoformat()
 status,data=client.request('POST',client.session+'/streams/hls',f'<dash xmlns="http://www.slingbox.com"><current_gmt_time>{stamp}</current_gmt_time></dash>'.encode())
 Path('airtv-plex-bridge/.local/austin-hls-init.xml').write_bytes(data);print('HLS init',status,'bytes',len(data),flush=True)
 try:
  root=ET.fromstring(data);print('HLS resources',[(e.tag.split('}')[-1],dict(e.attrib),(e.text or '').strip()[:120])for e in root.iter()],flush=True)
 except ET.ParseError:print('HLS result prefix',data[:100],flush=True)
 import time
 playlist=ET.fromstring(data).text.strip()

 time.sleep(5)
 for port,path in [(5401,playlist),(5401,'/slingbox'+playlist),(5401,'/slingbox'+client.session+'/streams/hls'+playlist),(8888,playlist),(8888,'/slingbox'+playlist)]:
  try:
   status,data=client.request('GET',path,raw=True,port=port,query=True)
   Path(f'airtv-plex-bridge/.local/austin-playlist-{port}-{len(path)}.m3u8').write_bytes(data)
   print('Playlist path test',port,path,status,'bytes',len(data),'encryption',b'EXT-X-KEY' in data,flush=True)
   print('Playlist structure',[line.split('URI=')[0] if 'URI='in line else line for line in data.decode(errors='replace').splitlines() if line.startswith('#')],flush=True)
  except Exception as e:print('Playlist path test',port,path,type(e).__name__,flush=True)

finally:
 try:
  status,_=client.request('DELETE',client.links['streams']);print('Own stream stop',status,flush=True)
 finally:
  if len(sys.argv)==1:client.close();print('Own session deleted',flush=True)
