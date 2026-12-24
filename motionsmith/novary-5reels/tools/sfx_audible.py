# every effect against what plays with it, on a phone (mono, 250-8000 Hz)
import json,subprocess,sys,numpy as np
from concurrent.futures import ThreadPoolExecutor
P='/home/user/chatnar/motionsmith/'+sys.argv[1]+'/'; SR=16000
def rd(f,a=0,d=None):
    r=subprocess.run(['ffmpeg','-nostdin','-threads','1','-v','error','-ss',str(a)]+(['-t',str(d)] if d else [])+['-i',f,'-af','pan=mono|c0=.5*c0+.5*c1,highpass=f=250,lowpass=f=8000','-ar',str(SR),'-f','f32le','-'],capture_output=True).stdout
    return np.frombuffer(r,np.float32)
import os
C=json.load(open(P+'audio/cues.json'))['cues']
def lv(x,q=90):
    n=1600; v=[np.sqrt(np.mean(x[i:i+n]**2)) for i in range(0,max(1,len(x)-n),n//2)]; return 20*np.log10(np.percentile(v,q)+1e-9) if len(v) else -180
import glob
def path(c): 
    for p in (P+'audio/'+c['file'],P+'assets/sfx/'+os.path.basename(c['file']),P+c['file']):
        if os.path.exists(p): return p
vo=rd(P+'assets/vo/vo_mix.wav'); E=[c for c in C if '/music/' not in c['file']]
def norm(f,s):
    r=subprocess.run(['ffmpeg','-nostdin','-threads','1','-v','error','-ss',str(s),'-i',f,'-ac','2','-ar','48000','-f','f32le','-'],capture_output=True).stdout
    return -1-20*np.log10(np.abs(np.frombuffer(r,np.float32)).max()+1e-9)
def one(c):
    d=c.get('dur') or 2.0; s=c.get('skip') or 0; x=rd(path(c),s,min(d,3))*10**(norm(path(c),s)/20); i=int(c['t']*SR); return (c['t'],os.path.basename(c['file']),round(c['gain'],1),round(lv(x,100)+c['gain']),round(lv(vo[i:i+int(min(d,3)*SR)],70)))
with ThreadPoolExecutor(3) as ex: R=list(ex.map(one,E))
for r in sorted(R): print(('QUIET ' if r[3]<-46 else '      ')+f"{r[0]:7.2f} {r[1]:24s} gain {r[2]:6} peak {r[3]:5} dB   voice {r[4]:5} dB")
