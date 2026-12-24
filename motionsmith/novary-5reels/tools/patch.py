#!/usr/bin/env python3
# patch.py project name dur ver "a-b,c-d" : render only frames [a,b) again (4 at a time) and splice them into cache/seg/seg0-3, then 1080p + 720p.
# Patched pieces are kept in cache/patch so a later patch builds on earlier ones.
import sys, os, subprocess as sp, json, math, time
P='/home/user/chatnar/motionsmith/'+sys.argv[1]; name,D,V=sys.argv[2],float(sys.argv[3]),sys.argv[4]
R=sorted(tuple(map(int,x.split('-'))) for x in sys.argv[5].split(',') if x) if len(sys.argv)>5 else []
os.chdir(P); os.makedirs('cache/patch',exist_ok=True); N=math.floor(D*30); Q=(N+3)//4
st='cache/patch/list.json'; L=json.load(open(st)) if os.path.exists(st) else []
jobs=[]
for a,b in R:
    n=max(1,round((b-a)/90)) if b-a>120 else 1
    for i in range(n):
        x=a+(b-a)*i//n; y=a+(b-a)*(i+1)//n; jobs.append((x,y,f'{V}_{x}_{y}'))
run=[]; t=time.time()
def go(j):
    x,y,k=j; return sp.Popen(['node','src/render.js','--from',repr(x/30),'--to',repr(y/30),'--fps','30','--scale','1','--out','cache/patch','--name',k],stdout=open(f'cache/patch/{k}.txt','w'),stderr=sp.STDOUT)
todo=jobs[:]
while todo or run:
    while todo and len(run)<4: run.append(go(todo.pop(0)))
    run=[p for p in run if p.poll() is None]; time.sleep(0.3)
cnt=lambda f:int(sp.check_output(['ffprobe','-v','error','-count_packets','-select_streams','v','-show_entries','stream=nb_read_packets','-of','csv=p=0',f]).decode().strip().strip(','))
for x,y,k in jobs:
    c=cnt(f'cache/patch/{k}.mp4'); assert c==y-x,(k,c,y-x); L.append([x,y,k])
json.dump(L,open(st,'w'))
own=[None]*N   # which source each frame comes from; later patches win
for i in range(4):
    for f in range(i*Q,min(N,(i+1)*Q)): own[f]=(f'cache/seg/seg{i}.mp4',i*Q)
for x,y,k in L:
    for f in range(x,min(y,N)): own[f]=(f'cache/patch/{k}.mp4',x)
parts=[]; s=0
for f in range(1,N+1):
    if f==N or own[f]!=own[s]: parts.append((own[s][0],s-own[s][1],f-own[s][1])); s=f
assert sum(b-a for _,a,b in parts)==N
inp=[]; fc=''
for i,(f,a,b) in enumerate(parts): inp+=['-i',f]; fc+=f'[{i}:v]trim=start_frame={a}:end_frame={b},setpts=PTS-STARTPTS[v{i}];'
fc+=''.join(f'[v{i}]' for i in range(len(parts)))+f'concat=n={len(parts)}:v=1:a=0,fps=30,scale=in_color_matrix=bt601:out_color_matrix=bt709:out_range=tv,setparams=colorspace=bt709:color_primaries=bt709:color_trc=bt709:range=tv[v]'
O=f'renders/final/{name} {V}'; col='-colorspace bt709 -color_primaries bt709 -color_trc bt709 -color_range tv'.split()
sp.check_call(['ffmpeg','-nostdin','-loglevel','error','-y',*inp,'-i','renders/audio/mix.wav','-filter_complex',fc,'-map','[v]','-map',f'{len(parts)}:a',*col,'-c:v','libx264','-crf','19','-preset','medium','-pix_fmt','yuv420p','-r','30','-c:a','aac','-b:a','256k','-ar','44100','-shortest','-movflags','+faststart',f'{O} - 1080p.mp4'])
sp.check_call(['ffmpeg','-nostdin','-loglevel','error','-y','-i',f'{O} - 1080p.mp4','-vf','scale=720:1280:flags=lanczos',*col,'-c:v','libx264','-crf','21','-preset','medium','-c:a','copy','-movflags','+faststart',f'{O} - 720p.mp4'])
print('frames',cnt(f'{O} - 1080p.mp4'),cnt(f'{O} - 720p.mp4'),'expected',N,'pieces',len(parts),'took',round(time.time()-t),'s')
