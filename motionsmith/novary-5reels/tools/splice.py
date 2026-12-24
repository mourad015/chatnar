# splice.py old.mp4 new.mp4 "a-b,c-d": frames outside the ranges must match the old file; inside, no frozen or black run
import subprocess,sys,numpy as np
def fr(f):
    b=subprocess.run(['ffmpeg','-nostdin','-v','error','-i',f,'-vf','scale=54:96,format=gray','-f','rawvideo','-'],capture_output=True).stdout
    return np.frombuffer(b,np.uint8).reshape(-1,96*54).astype(np.int16)
a,b=fr(sys.argv[1]),fr(sys.argv[2]); print('frames',len(a),len(b)); n=min(len(a),len(b))
R=[tuple(map(int,x.split('-'))) for x in sys.argv[3].split(',')]; ins=np.zeros(n,bool)
for s,e in R: ins[s:e]=1
d=np.abs(a[:n]-b[:n]).mean(1); out=[i for i in range(n) if not ins[i] and d[i]>1.5]
print('outside ranges changed:',len(out),out[:20]); print('max diff outside',round(float(d[~ins].max()),2))
for s,e in R: print(s,e,'mean change',round(float(d[s:e].mean()),2),'black',int((b[s:e].mean(1)<2).sum()))
