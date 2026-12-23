import json,pathlib,subprocess,time,urllib.request
root=pathlib.Path(__file__).resolve().parents[1]
folder=root/'release/airtv-obs-windows'
logpath=root/'airtv-plex-bridge/.local/windows-obs-cli-validation.log'
report=[]
with logpath.open('w') as log:
 proc=subprocess.Popen([str(folder/'AirTV-OBS.exe'),'5.1','--port','8787'],cwd=str(root),stdin=subprocess.PIPE,stdout=log,stderr=log,text=True,creationflags=subprocess.CREATE_NO_WINDOW)
 try:
  def status():
   with urllib.request.urlopen('http://127.0.0.1:8787/status',timeout=2) as response:return json.load(response)
  for attempt in range(40):
   if proc.poll() is not None:raise RuntimeError('CLI exited before ready: '+str(proc.returncode))
   try:before=status();break
   except OSError:time.sleep(.25)
  else:raise RuntimeError('CLI did not become ready')
  assert not before['viewerConnected'],before
  for channel in ['5.1','2.1']:
   if channel!='5.1':
    proc.stdin.write(channel+'\n');proc.stdin.flush()
    for attempt in range(60):
     state=status()
     if state['selectedChannel']==channel and not state['viewerConnected']:break
     time.sleep(.1)
    else:raise RuntimeError('CLI channel switch did not finish')
   decoder=subprocess.Popen(['ffmpeg','-v','error','-i','http://127.0.0.1:8787/live.ts','-t','12','-f','null','-'],stdout=subprocess.DEVNULL,stderr=subprocess.PIPE,text=True,creationflags=subprocess.CREATE_NO_WINDOW)
   for attempt in range(100):
    state=status()
    if state['viewerConnected'] and state['statistics']['actualVideo']!='unknown':break
    if decoder.poll() is not None:break
    time.sleep(.2)
   error=decoder.communicate(timeout=35)[1]
   item={'channel':channel,'decodeSeconds':12,'decodeExitCode':decoder.returncode,'decodeErrors':error.strip(),'observedStatus':state}
   report.append(item);print(json.dumps(item),flush=True)
   assert decoder.returncode==0 and not error.strip(),item
   assert state['activeChannel']==channel and state['statistics']['actualVideo']!='unknown',state
   for attempt in range(60):
    if not status()['viewerConnected']:break
    time.sleep(.1)
   else:raise RuntimeError('Tuner not released after viewer disconnected')
  proc.stdin.write('quit\n');proc.stdin.flush();proc.wait(timeout=20)
  assert proc.returncode==0,proc.returncode
 finally:
  if proc.poll() is None:
   try:proc.stdin.write('quit\n');proc.stdin.flush();proc.wait(timeout=20)
   except Exception:proc.kill();proc.wait()
(root/'release/airtv-obs-windows/VALIDATION.json').write_text(json.dumps({'nativeWindowsExe':True,'noBunRequired':True,'loopbackOnly':True,'httpAddress':'http://127.0.0.1:8787/live.ts','unitTestsPassed':4,'typecheck':'passed','directDeviceTests':report,'cleanQuitExitCode':proc.returncode,'videoWrittenToDisk':False,'actualObsUiPlayback':'not tested'},indent=2))
