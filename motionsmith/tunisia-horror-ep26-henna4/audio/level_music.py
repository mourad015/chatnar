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
def phone(x,lo=230): # splits the music in two: what a phone speaker plays, and the deep bass under it
    n=1<<int(np.ceil(np.log2(len(x)+4096))); f=np.fft.rfftfreq(n,1/SR); H=1/(1+(lo/np.maximum(f,1e-3))**6)
    hi=np.stack([np.fft.irfft(np.fft.rfft(x[:,i],n)*H,n)[:len(x)] for i in range(x.shape[1])],1); return hi,x-hi
def mono_ok(x): # left and right must not cancel on a one-speaker phone: turn the right side by 90 degrees when they do
    loss=10*np.log10((x**2).mean()/(((x[:,0]+x[:,1])/2)**2).mean()+1e-9)
    if loss<3.2: return x
    n=len(x); X=np.fft.rfft(x[:,1]); X[1:]*=-1j; return np.stack([x[:,0],np.fft.irfft(X,n)],1)
def level(c):
    if c['file'].count('/lv/'): return c
    os.makedirs('../assets/music/lv',exist_ok=True); out='../assets/music/lv/%s_%g_%g_q.wav'%(os.path.basename(c['file'])[:-4],c.get('skip',0),round(c['dur'],2))
    if not os.path.exists(out):
        x=read(c['file'],c.get('skip',0),c['dur']+0.3); x=mono_ok(x); hi,lo=phone(x); k=np.hanning(11); k/=k.sum(); sm=lambda g:np.convolve(np.pad(g,5,mode='edge'),k,'valid'); at=lambda t,g:(10**(np.interp(np.arange(len(x)),t,sm(g))/20))[:,None]
        t,l=curve(hi); med=np.percentile(l,65); up=np.clip(med-l,-16,18)*0.9; _,b=curve(lo) # the audible part sits at one level
        y=hi*at(t,up)+lo*at(t,np.minimum(up,med+2-b)); y*=min(1,0.95/np.abs(y).max()) # and the bass never outweighs it
        subprocess.run(['ffmpeg','-nostdin','-loglevel','error','-y','-f','f32le','-ac','2','-ar',str(SR),'-i','-','-c:a','pcm_s16le',out],input=y.astype(np.float32).tobytes(),check=True)
    d=dict(c,file=out); d.pop('skip',None); return d

import subprocess as _sp
_len=lambda f: float(_sp.run(['ffprobe','-v','error','-show_entries','format=duration','-of','csv=p=0',f],capture_output=True,text=True).stdout)
def chain(C): # beds that run out are laid again, with a crossfade
    out=[]
    for c in C:
        beds=('es-rain-car','es-engine-idle','es-fire','heartbeat','wind-eerie','drone-deep')
        if not any(x in c['file'] for x in beds) or not c.get('dur'): out.append(c); continue
        L=_len(c['file'])-c.get('skip',0); x=0.04 if 'heartbeat' in c['file'] else 0.9
        if L>=c['dur']-0.05: out.append(c); continue
        t,end,first=c['t'],c['t']+c['dur'],True
        while end-t>0.15:
            sk=c.get('skip',0) if first else (0 if 'heartbeat' in c['file'] else min(1.0,c.get('skip',0) or 1.0)); d=min(end-t,_len(c['file'])-sk-0.05); last=t+d>=end-0.06
            out.append(dict(c,t=round(t,3),skip=sk,dur=round(d,3),fadein=c.get('fadein',0.05) if first else x,fadeout=c.get('fadeout',0.3) if last else x))
            if last: break
            t+=d-x; first=False
    return out
