# the anklets walking in the corridor: five steps, each a cluster of small bells (made here, no recording)
import numpy as np, wave
SR=44100; r=np.random.default_rng(7); STEP=0.62; n=int((STEP*5+0.6)*SR); out=np.zeros((n,2))
for s in range(5):
    amp=0.75+0.06*s # they come closer
    for hit,(dt,k) in enumerate(((0.0,1.0),(0.13,0.45))): # the heel, then the rattle after it
        for i in range(9):
            t0=s*STEP+dt+abs(r.normal(0,0.018))+0.006*i; f=r.uniform(2300,5200); d=r.uniform(0.05,0.16); L=int(0.45*SR); t=np.arange(L)/SR
            x=sum(a*np.sin(2*np.pi*f*m*t+r.uniform(0,6.28))*np.exp(-t/(d*q)) for m,a,q in ((1,1,1),(1.51,0.5,0.7),(2.03,0.3,0.45)) if f*m<15000)
            x*=np.minimum(1,t/0.0015)*amp*k*r.uniform(0.4,1); a=int(t0*SR); p=r.uniform(0.35,0.65); e=min(L,n-a); out[a:a+e,0]+=x[:e]*(1-p); out[a:a+e,1]+=x[:e]*p
for d,g in ((0.041,0.22),(0.083,0.14),(0.137,0.09)): # stone corridor
    k=int(d*SR); out[k:]+=out[:-k]*g
out*=0.5/np.abs(out).max(); w=wave.open('../assets/sfx/anklet-steps.wav','wb'); w.setnchannels(2); w.setsampwidth(2); w.setframerate(SR); w.writeframes((out*32767).astype('<i2').tobytes()); w.close()
