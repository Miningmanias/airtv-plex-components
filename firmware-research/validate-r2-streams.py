import json,subprocess,pathlib
root=pathlib.Path(__file__).resolve().parents[1]
results=[]
for name in ['cadence-decrypted-r2','container-r2-cbs','container-r2-nbc']:
 p=root/'airtv-plex-bridge/.local'/f'{name}.ts'
 data=p.read_bytes()
 aligned=len(data)%188==0 and all(data[i]==0x47 for i in range(0,len(data),188))
 proc=subprocess.run(['ffprobe','-v','error','-select_streams','v:0','-show_entries','packet=dts_time','-of','json',str(p)],capture_output=True,text=True,check=True)
 packets=json.loads(proc.stdout)['packets']; times=[float(x['dts_time']) for x in packets if 'dts_time' in x]
 gaps=[b-a for a,b in zip(times,times[1:])]
 dec=subprocess.run(['ffmpeg','-v','error','-i',str(p),'-f','null','-'],capture_output=True,text=True)
 interior=subprocess.run(['ffmpeg','-v','error','-i',str(p),'-t','40','-f','null','-'],capture_output=True,text=True)
 item=dict(sample=name,bytes=len(data),tsAligned=aligned,videoPackets=len(times),mediaSpanSeconds=times[-1]-times[0],maximumGapSeconds=max(gaps),gapsOver100ms=sum(g>.1 for g in gaps),backwardTimestamps=sum(g<0 for g in gaps),decodeExitCode=dec.returncode,decodeErrorLines=len(dec.stderr.strip().splitlines()),interiorDecodeSeconds=min(40,times[-1]-times[0]),interiorDecodeErrors=len(interior.stderr.strip().splitlines()))
 results.append(item)
 print(json.dumps(item))
 if not aligned or item['gapsOver100ms'] or item['backwardTimestamps'] or dec.returncode or interior.returncode or interior.stderr.strip(): raise SystemExit('Stream validation failed')
(root/'release/airtv-portainer-r2-ds425/STREAM-VALIDATION.json').write_text(json.dumps(results,indent=2))

