
# per-phrase level ride on vo_t (keeps timing). backup vo_t0.wav
import json,subprocess,numpy as np,shutil,os
if not os.path.exists('assets/vo/vo_t0.wav'): shutil.copy('assets/vo/vo_t.wav','assets/vo/vo_t0.wav')
SR=48000; v=np.frombuffer(subprocess.run(['ffmpeg','-v','error','-i','assets/vo/vo_t0.wav','-ac','1','-ar',str(SR),'-f','f32le','-'],capture_output=True).stdout,np.float32)
P=json.load(open('plan/beats.json'))['phrases']; g=np.zeros(len(v),np.float32); n=int(.1*SR); T=-22.5; out=[]
for i,p in enumerate(P):
    a=int(p['start']*SR); b=int((P[i+1]['start'] if i+1<len(P) else len(v)/SR)*SR); x=v[a:b]; fr=x[:len(x)//n*n].reshape(-1,n); r=20*np.log10(np.sqrt((fr**2).mean(1))+1e-9) if len(fr) else np.array([-60.]); r=r[r>-48]; L=10*np.log10((10**(r/10)).mean()) if len(r) else T
    q=float(np.clip(0.8*(T-L),-4,9)); g[(0 if i==0 else a):b]=q; out.append(f"{i}:{L:.0f}{q:+.0f}")
k=int(.08*SR); c=np.cumsum(np.concatenate([[0],np.pad(g,(k//2,k-k//2-1),mode='edge')])); g=(c[k:]-c[:-k])/k
y=v*10**(g[:len(v)]/20)
subprocess.run(['ffmpeg','-v','error','-y','-f','f32le','-ar',str(SR),'-ac','1','-i','-','-af','alimiter=limit=0.89:attack=3:release=60:level=disabled','-ar','48000','-ac','1','assets/vo/vo_t.wav'],input=y.astype(np.float32).tobytes(),check=True)
print(' '.join(out))
