# Part 2 voice: one recorded voice for everyone -> each character gets its own sound; designed silences; the hook clip.
# in: assets/vo/vo_t.wav (tightened) + plan/beats.json (aligned to vo_t). out: assets/vo/vo_final.wav, shifted beats (+hook phrase), src/beats.js
import json, subprocess, sys
VT='assets/vo/vo_t.wav'; SR=48000
def run(args): subprocess.run(['ffmpeg','-nostdin','-y','-loglevel','error']+args,check=True)
def dur(f): return float(subprocess.run(['ffprobe','-v','error','-show_entries','format=duration','-of','csv=p=0',f],capture_output=True,text=True).stdout)
PHONE='highpass=f=360,lowpass=f=3300,acompressor=threshold=-22dB:ratio=4:attack=5:release=80'
FX={ 'g':  f'rubberband=pitch=0.76,{PHONE},volume=%sdB',                                                    # grandpa: older, lower, on a phone speaker
     's':  'rubberband=pitch=1.05,highpass=f=500,lowpass=f=6500,chorus=0.6:0.9:45|62:0.4|0.32:0.3|0.45:2|1.4,aecho=0.8:0.7:80|170:0.45|0.28,volume=%sdB',   # the whisper in the wardrobe
     'gm': 'rubberband=pitch=0.9,lowpass=f=2000,aecho=0.7:0.5:35|70:0.35|0.2,volume=%sdB',                       # grandma, shouting through the door
     'sm': 'rubberband=pitch=0.95,lowpass=f=6000,chorus=0.7:0.9:55:0.4:0.25:2,aecho=0.8:0.75:95|190:0.45|0.3,volume=%sdB',  # her, in your mother's voice
     'me': f'{PHONE},volume=%sdB' }                                                                             # your own voice note
R=[(56.08,58.09,'g',GAIN:=None)] if False else None
RANGES=[(56.08,58.09,'g'),(62.31,64.21,'s'),(69.61,72.65,'gm'),(80.09,82.52,'g'),(127.00,128.35,'sm'),(136.01,137.56,'me')]
G=json.load(open('audio/vo_gains.json')) if len(sys.argv)>1 and sys.argv[1]=='gains' else {}
D=dur(VT); parts=[]; p=0.0
for i,(a,b,k) in enumerate(RANGES):
    if a>p: parts.append((p,a,None))
    parts.append((a,b,(k,i))); p=b
parts.append((p,D,None))
f=''
for i,(a,b,fx) in enumerate(parts):
    chain=f'atrim={a:.3f}:{b:.3f},asetpts=PTS-STARTPTS'
    if fx: chain+=','+FX[fx[0]]%G.get(str(fx[1]),0)+f',apad=whole_dur={b-a:.3f},atrim=0:{b-a:.3f}'
    f+=f'[0:a]{chain},aresample={SR}[p{i}];'
f+=''.join(f'[p{i}]' for i in range(len(parts)))+f'concat=n={len(parts)}:v=0:a=1,alimiter=limit=0.89:attack=3:release=60:level=disabled[o]'
run(['-i',VT,'-filter_complex',f,'-map','[o]','-ar',str(SR),'-ac','1','assets/vo/vo_fx.wav'])
print('fx', dur('assets/vo/vo_fx.wav'), 'src', D)
if len(sys.argv)>1 and sys.argv[1]=='fxonly': sys.exit()
# designed silences (time in vo_t, seconds added): before the knocks, before «وصلتي يا بنتي؟», after the light goes out, before your own voice note
SIL=[(66.90,0.5),(127.00,0.7),(129.42,0.5),(136.00,0.7)]
# the hook: grandpa's line, the whisper copying him one second late, then silence
HA,HB=56.08,58.09; WA,WB=62.31,64.21; LAG=1.0; HOOK=round(LAG+(WB-WA)+0.75,3)
f=f'[0:a]atrim={HA}:{HB},asetpts=PTS-STARTPTS,volume=5dB[h1];[0:a]atrim={WA}:{WB},asetpts=PTS-STARTPTS,adelay={int(LAG*1000)},volume=3dB[h2];[h1][h2]amix=inputs=2:normalize=0,alimiter=limit=0.89:attack=3:release=60:level=disabled,apad=whole_dur={HOOK},atrim=0:{HOOK}[hk];'
cuts=[0.0]+[t for t,_ in SIL]+[D]; n=0; lab=['[hk]']
for i in range(len(cuts)-1):
    f+=f'[0:a]atrim={cuts[i]:.3f}:{cuts[i+1]:.3f},asetpts=PTS-STARTPTS[s{i}];'; lab.append(f'[s{i}]')
    if i<len(SIL): f+=f'anullsrc=r={SR}:cl=mono,atrim=0:{SIL[i][1]}[z{i}];'; lab.append(f'[z{i}]')
f+=''.join(lab)+f'concat=n={len(lab)}:v=0:a=1[o]'
run(['-i','assets/vo/vo_fx.wav','-filter_complex',f,'-map','[o]','-ar',str(SR),'-ac','1','assets/vo/vo_final.wav'])
sh=lambda t: round(t+HOOK+sum(d for x,d in SIL if t>=x-1e-6),3)
BJ=json.load(open('plan/beats_t.json')); ph=BJ['phrases']
for q in ph:
    q['start']=sh(q['start']); q['end']=sh(q['end'])
    for w in q['words']: w['t']=sh(w['t'])
g=[w for w in json.load(open('plan/beats_t.json'))['phrases'][19]['words']]
ph.append(dict(i=len(ph),start=0.0,end=round(LAG+(WB-WA),3),text='«يا كبدي… اسمعني مليح.»',words=[dict(w=w['w'],t=round(max(0.02,w['t']-HA),3)) for w in g]))
tot=dur('assets/vo/vo_final.wav')
json.dump(dict(audio='assets/vo/vo_final.wav',duration=tot,hook=dict(H=HOOK,lag=LAG),sil=SIL,ranges=[(sh(a),sh(b),k) for a,b,k in RANGES],phrases=ph),open('plan/beats.json','w'),ensure_ascii=False,indent=1)
open('src/beats.js','w').write('export const BEATS='+json.dumps(ph,ensure_ascii=False)+f';\nexport const HOOK={HOOK};\n')
print('final', tot, 'HOOK', HOOK)
