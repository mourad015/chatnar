# sfx_level.py project : after gains.py. Bring every effect to a fixed distance under the voice (phone band), then mix again
import json,subprocess,sys,os,re,numpy as np
from concurrent.futures import ThreadPoolExecutor
P='/home/user/chatnar/motionsmith/'+sys.argv[1]+'/'; SR=16000; FW=os.path.expanduser('~/.framewright/engines/motion-video-director/3.8.1/motion-video-director/framewright/fw-sfx.mjs')
def rd(f,a=0,d=None,band=True,sr=SR):
    r=subprocess.run(['ffmpeg','-nostdin','-threads','1','-v','error','-ss',str(a)]+(['-t',str(d)] if d else [])+['-i',f,'-af','pan=mono|c0=.5*c0+.5*c1'+(',highpass=f=250,lowpass=f=8000' if band else ''),'-ar',str(sr),'-f','f32le','-'],capture_output=True).stdout
    return np.frombuffer(r,np.float32)
def lv(x,q):
    n=1600; v=[np.sqrt(np.mean(x[i:i+n]**2)) for i in range(0,max(1,len(x)-n),n//2)]; return 20*np.log10(np.percentile(v,q)+1e-9) if len(v) else -180
def path(c):
    for p in (P+'audio/'+c['file'],P+'assets/sfx/'+os.path.basename(c['file']),P+c['file']):
        if os.path.exists(p): return p
J=json.load(open(P+'audio/cues.json')); vo=rd(P+'assets/vo/vo_mix.wav')
def norm(f,s): # the engine raises every file to -1 dBFS peak (after skip) before the gain: measure that lift
    r=subprocess.run(['ffmpeg','-nostdin','-threads','1','-v','error','-ss',str(s),'-i',f,'-ac','2','-ar','48000','-f','f32le','-'],capture_output=True).stdout
    return -1-20*np.log10(np.abs(np.frombuffer(r,np.float32)).max()+1e-9)
def under(n): # dB below the voice, most it may be raised
    if re.search('es-hit|slam|jump|sting|impact|scream',n): return 7,16
    if re.search('boom|thud|heartbeat',n): return 15,8
    if re.search('swish|whoosh|wind|fire|whisper|buzz|hum|drip|ambien|room|crowd|smoke|hiss',n): return 17,14
    return 13,16
def one(c):
    if '/music/' in c['file']: return
    n=os.path.basename(c['file']); d=min(c.get('dur') or 2.0,3); s=c.get('skip') or 0; f=path(c); L=norm(f,s); p=lv(rd(f,s,d),100)+L; full=lv(rd(f,s,d,False),100)+L; i=int(c['t']*SR); v=min(-20,max(-28,lv(vo[i:i+int(d*SR)],70)))
    u,up=under(n); want=v-u-p; g=c['gain']; new=min(want,g+up,-15-full,-5); c['gain']=round(float(new),1); return c['t'],n,g,c['gain'],round(p+c['gain']-v)
with ThreadPoolExecutor(4) as ex: R=[r for r in ex.map(one,J['cues']) if r]
json.dump(J,open(P+'audio/cues.json','w'),ensure_ascii=False,indent=0); os.chdir(P+'audio'); subprocess.run(['node',FW,'cues.json'],check=True,capture_output=True)
print(len(R),'effects; raised',sum(r[3]>r[2] for r in R),'lowered',sum(r[3]<r[2] for r in R))
for r in sorted(R):
    if r[4]<-25 or r[4]>-10: print('  check',r)
