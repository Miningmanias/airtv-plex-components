import json,pathlib,subprocess
root=pathlib.Path(__file__).resolve().parents[1]
results=[]
for name in ['1080-r2-single-cbs','1080-r2-dual-cbs','1080-r2-dual-nbc','1080-r2-single-recheck']:
 p=root/'airtv-plex-bridge/.local'/f'{name}.ts'
 data=p.read_bytes()
 pr=subprocess.run(['ffprobe','-v','error','-select_streams','v:0','-show_entries','stream=width,height,field_order,r_frame_rate:packet=dts_time','-of','json',str(p)],check=True,capture_output=True,text=True)
 info=json.loads(pr.stdout); times=[float(x['dts_time']) for x in info['packets'] if 'dts_time' in x];gaps=[b-a for a,b in zip(times,times[1:])]
 seconds=18 if name=='1080-r2-single-cbs' else 40
 dec=subprocess.run(['ffmpeg','-v','error','-i',str(p),'-t',str(seconds),'-vf','bwdif=mode=send_field:parity=auto:deint=interlaced','-f','null','-'],capture_output=True,text=True)
 item=dict(sample=name,bytes=len(data),streams=info['streams'],videoPackets=len(times),mediaSpanSeconds=times[-1]-times[0],maximumFrameGapSeconds=max(gaps),gapsOver100ms=sum(x>.1 for x in gaps),backwardTimestamps=sum(x<0 for x in gaps),tsAligned=len(data)%188==0 and all(data[i]==0x47 for i in range(0,len(data),188)),deinterlaceDecodeSeconds=seconds,decodeExitCode=dec.returncode,decodeErrors=dec.stderr.strip())
 results.append(item);print(json.dumps(item))
(root/'firmware-research/1080-VALIDATION.json').write_text(json.dumps(results,indent=2))
if any(x['gapsOver100ms'] or x['backwardTimestamps'] or not x['tsAligned'] or x['decodeExitCode'] or x['decodeErrors'] for x in results):raise SystemExit('Validation failed')

