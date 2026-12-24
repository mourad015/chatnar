# holds each music section at a steady loudness, so the bed neither vanishes nor swells over the voice
import os, subprocess, numpy as np
SR=44100
def kw(x): # BS.1770 weighting, applied as a frequency response
    n=1<<int(np.ceil(np.log2(len(x)+4096))); z=np.exp(-2j*np.pi*np.arange(n//2+1)/n); H=1
    for B,A in (((1.5308412300,-2.6509799952,1.1690790799),(1,-1.6636551132,0.7125954281)),((1,-2,1),(1,-1.9891696736,0.9891990357))): H=H*(B[0]+B[1]*z+B[2]*z*z)/(A[0]+A[1]*z+A[2]*z*z)
    return np.stack([np.fft.irfft(np.fft.rfft(x[:,i],n)*H,n)[:len(x)] for i in range(x.shape[1])],1)
def read(f,skip=0,dur=None):
    a=['ffmpeg','-nostdin','-loglevel','error','-ss',str(skip)]+(['-t',str(dur)] if dur else [])+['-i',f,'-f','f32le','-ac','2','-ar',str(SR),'-']
    return np.frombuffer(subprocess.run(a,capture_output=True,check=True).stdout,np.float32).reshape(-1,2).astype(float)
def curve(x,win=1.2,hop=0.1): # loudness every 0.1 s
    p=np.cumsum(np.r_[0,(kw(x)**2).sum(1)]); n=len(x); c=np.arange(0,n,int(hop*SR)); h=int(win*SR/2); a=np.maximum(0,c-h); b=np.minimum(n,c+h)
    return c,-0.691+10*np.log10((p[b]-p[a])/(b-a)+1e-10)
def level(c):
    if c['file'].count('/lv/'): return c
    os.makedirs('../assets/music/lv',exist_ok=True); out='../assets/music/lv/%s_%g_%g.wav'%(os.path.basename(c['file'])[:-4],c.get('skip',0),round(c['dur'],2))
    if not os.path.exists(out):
        x=read(c['file'],c.get('skip',0),c['dur']+0.3); t,l=curve(x); med=np.median(l); g=np.clip(med-l,-16,14)*0.88
        k=np.hanning(11); k/=k.sum(); g=np.convolve(np.pad(g,5,mode='edge'),k,'valid'); y=x*(10**(np.interp(np.arange(len(x)),t,g)/20))[:,None]; y*=min(1,0.95/np.abs(y).max())
        subprocess.run(['ffmpeg','-nostdin','-loglevel','error','-y','-f','f32le','-ac','2','-ar',str(SR),'-i','-','-c:a','pcm_s16le',out],input=y.astype(np.float32).tobytes(),check=True)
    d=dict(c,file=out); d.pop('skip',None); return d
