import json,pathlib,subprocess
root=pathlib.Path(__file__).resolve().parents[1]
logfile=root/'airtv-plex-bridge/.local/container-r3-validation.log'
records=[json.loads(line) for line in logfile.read_text().splitlines() if line.startswith('{')]
results=[]
for channel,suffix in [('2.1','cbs'),('5.1','nbc')]:
 events=[r for r in records if r.get('channel')==channel]
 assert any(r['event']=='first-media' and r['firstByteMs']>0 for r in events)
 assert any(r['event']=='video-format' and r['actualVideo']['width']>0 for r in events)
 assert any(r['event']=='stream-stats' and r['receivedKbps']>0 for r in events)
 assert any(r['event']=='stream-released' and r['totalBytes']>0 for r in events)
 p=root/f'airtv-plex-bridge/.local/container-r3-{suffix}.ts'; data=p.read_bytes()
 probe=json.loads(subprocess.run(['ffprobe','-v','error','-select_streams','v:0','-show_entries','stream=width,height,field_order:packet=dts_time','-of','json',str(p)],check=True,capture_output=True,text=True).stdout)
 times=[float(x['dts_time']) for x in probe['packets'] if 'dts_time' in x]; gaps=[b-a for a,b in zip(times,times[1:])]
 dec=subprocess.run(['ffmpeg','-v','error','-i',str(p),'-t','18','-f','null','-'],capture_output=True,text=True)
 lastformat=[r['actualVideo'] for r in events if r['event']=='video-format'][-1]
 actual=probe['streams'][0]
 assert actual['width']==lastformat['width'] and actual['height']==lastformat['height']
 item=dict(channel=channel,video=actual,loggedVideo=lastformat,videoPackets=len(times),maximumGapSeconds=max(gaps),gapsOver100ms=sum(g>.1 for g in gaps),tsAligned=len(data)%188==0 and all(data[i]==0x47 for i in range(0,len(data),188)),decodeSeconds=18,decodeErrors=dec.stderr.strip(),events=len(events))
 assert item['gapsOver100ms']==0 and item['tsAligned'] and dec.returncode==0 and not dec.stderr.strip(),item
 print(json.dumps(item)); results.append(item)
release=root/'release/airtv-portainer-r3-ds425'
(release/'STREAM-VALIDATION.json').write_text(json.dumps(results,indent=2))
example=[r for r in records if r.get('channel')=='5.1' and r['event'] in ['stream-request','video-format','stream-stats','stream-released']]
(release/'LOG-EXAMPLE.jsonl').write_text('\n'.join(json.dumps(r) for r in example)+'\n')
