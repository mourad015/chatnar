import json, sys
# Reel 3 «اللواج 3» sound: Epidemic score + effects. Times from plan/beats.json (final voice).
BJ=json.load(open('../plan/beats.json')); B=BJ['phrases']; SH=json.load(open('../plan/shots.json'))
b=lambda i:B[i]['start']; e=lambda i:B[i]['end']; wt=lambda i,k:B[i]['words'][min(k,len(B[i]['words'])-1)]['t']
D=152.684; C=[]; FL=wt(0,6)+0.1; J1=wt(32,4)
MUS=('es-i-cant','es-miasma','es-sleep','es-spiral')
def cue(t,f,g,**k):
    d=dict(t=round(max(0,t),3),file=('../assets/music/' if f.startswith(MUS) else '../assets/sfx/')+f,gain=g,align='start'); d.update(k); C.append(d)
# ---- music
cue(0.0,'es-miasma.mp3',-20,skip=120,dur=b(3)-0.1,fadein=0.3,fadeout=0.4)                  # the hook
cue(b(3),'es-spiral.mp3',-9.5,skip=15,dur=b(5)-b(3),fadein=0.5,fadeout=0.8)                   # the recap
cue(b(5),'es-i-cant-see.mp3',-6,skip=0,dur=b(14)-b(5),fadein=1.0,fadeout=0.6)               # she comes in
cue(b(14),'es-miasma.mp3',-16,skip=30,dur=e(19)+0.1-b(14),fadein=0.8,fadeout=0.08)           # 3 am, the roof, the song
cue(b(21),'es-sleep-forever.mp3',-23,skip=40,dur=b(27)-b(21),fadein=1.2,fadeout=1.0)         # her face, her daughter
cue(b(27),'es-i-cant-see.mp3',-8,skip=95,dur=J1-0.5-b(27),fadein=0.8,fadeout=0.12)           # morning, two mothers
cue(J1+1.4,'es-sleep-forever.mp3',-19,skip=10,dur=D-(J1+1.4),fadein=1.5,fadeout=1.8)        # the choice
cue(b(14),'drone-deep.mp3',-27,skip=20,dur=e(19)+0.1-b(14),fadein=1.5,fadeout=0.08)
# ---- transitions
for s in SH[1:]:
    t,tr=s['t'],s['tr']
    if tr.startswith('whip'): cue(t-0.2,'swish-bright.mp3',-26)
    elif tr=='zoom': cue(t-0.25,'swish-harsh.mp3',-27)
    elif tr=='flash': cue(t-0.05,'camera-flash.mp3',-26)
    elif tr in('cloth','fog'): cue(t-0.35,'whoosh-reverse.mp3',-27)
    elif tr=='glitch': cue(t-0.1,'glitch.mp3',-24)
    elif tr=='dip': cue(t-0.1,'dark-thud.mp3',-25)
    elif tr=='slam': cue(t-0.03,'tr-boom-dark.mp3',-20)
# ---- the hook
cue(0.0,'es-hit-scary.mp3',-16,dur=1.4,fadeout=0.6); cue(0.0,'drips.mp3',-24,dur=FL,fadein=0.2,fadeout=0.1)
cue(FL-0.02,'es-hit-loud.mp3',-9,dur=0.9,fadeout=0.4); cue(FL,'es-whisper-f.mp3',-18,dur=0.6,fadeout=0.2); cue(FL,'tr-boom-deep.mp3',-16)
cue(b(1),'tr-boom-dark.mp3',-18); cue(b(2),'es-whisper-swell.mp3',-26,dur=1.2,fadeout=0.3)
# ---- recap
cue(b(3),'van-engine.mp3',-27,dur=wt(3,7)-b(3),fadein=0.3,fadeout=0.4); cue(wt(3,7),'steps-wet-tiles.mp3',-22,dur=b(4)-wt(3,7),fadeout=0.3)
cue(b(4),'pops.mp3',-20); cue(wt(4,3),'ding.mp3',-21); cue(wt(4,5),'ding.mp3',-21); cue(b(5),'door-creak.mp3',-18,dur=1.4,fadeout=0.4)
# ---- she comes in
cue(b(6),'drips.mp3',-18,dur=e(8)-b(6),fadein=0.2,fadeout=0.4); cue(b(8),'steps-wet-tiles.mp3',-21,dur=1.4,fadeout=0.3); cue(wt(8,3),'whoosh-evil.mp3',-24)
cue(b(9),'heartbeat.mp3',-26,dur=e(9)-b(9),fadeout=0.3); cue(b(11),'paper-flip.mp3',-26); cue(b(12),'cup-saucer.mp3',-20); cue(wt(12,1),'coffee-pour.mp3',-24,dur=1.0,fadeout=0.3)
cue(b(13),'steps-stone.mp3',-24,dur=1.4,fadeout=0.3)
# ---- 3 am, the roof, the song
cue(b(13)+1.6,'wind-eerie.mp3',-27,dur=e(19)+0.1-b(13)-1.6,fadein=0.6,fadeout=0.08); cue(b(14),'clock-tick.mp3',-24,dur=e(14)-b(14)+0.4,fadeout=0.2)
cue(wt(15,3),'steps-wet-tiles.mp3',-17,dur=e(15)-wt(15,3)+0.3,fadeout=0.3); cue(wt(15,5),'drips.mp3',-20,dur=1.6,fadeout=0.4)
cue(wt(16,5),'skin-rub.mp3',-19,dur=e(16)-wt(16,5)+0.6,fadeout=0.3); cue(b(17),'es-whisper-swell.mp3',-23,dur=e(17)-b(17),fadein=0.3,fadeout=0.3)
cue(b(18),'heartbeat.mp3',-21,dur=e(19)+0.1-b(18),fadein=0.3,fadeout=0.08)
cue(b(20)-0.15,'tinnitus.mp3',-31,dur=1.4,fadeout=0.6)
# ---- her face, her daughter
cue(b(21)+0.25,'whoosh-reverse.mp3',-22); cue(wt(22,6),'crying.mp3',-33,dur=b(23)-wt(22,6),fadein=0.4,fadeout=0.6)
cue(wt(23,8),'es-splash-big.mp3',-8,dur=2.4,fadeout=0.8); cue(wt(23,8),'tr-boom-deep.mp3',-20)
cue(b(25),'skin-rub.mp3',-24,dur=1.4,fadeout=0.4); cue(b(26),'es-whisper-swell.mp3',-22,dur=1.6,fadein=0.2,fadeout=0.4)
# ---- morning, two mothers
cue(b(28),'cup-saucer.mp3',-22); cue(wt(28,4),'pour-bowl.mp3',-26,dur=1.0,fadeout=0.3); cue(b(29),'door-creak.mp3',-22,dur=1.0,fadeout=0.3)
cue(b(30),'tr-boom-dark.mp3',-15); cue(b(31),'es-whisper-f.mp3',-25,skip=3,dur=e(31)-b(31),fadein=0.2,fadeout=0.3)
cue(wt(32,2),'cup-saucer.mp3',-19); cue(J1,'es-hit-loud.mp3',-8,dur=1.6,fadeout=0.6); cue(J1+0.02,'js-evil-impact.mp3',-15); cue(J1,'drips.mp3',-12,dur=1.8,fadeout=0.6)
# ---- the choice
cue(wt(34,0)-0.3,'ding.mp3',-24); cue(b(35)-0.3,'ding.mp3',-24); cue(b(36)-0.35,'ding.mp3',-24)
cue(wt(35,2),'van-engine.mp3',-27,dur=2.4,fadein=0.3,fadeout=0.6); cue(wt(36,2),'es-whisper-swell.mp3',-24,dur=1.6,fadein=0.3,fadeout=0.4)
cue(e(38)+0.3,'es-hit-scary.mp3',-14,dur=1.6,fadeout=0.8)
import os
EXTRA=float(os.environ.get('EXTRA','5'))
for c in C:
    if '/music/' not in c['file'] and any(j-0.1<=c['t']<=j+0.3 for j in [FL,J1]): c['gain']-=EXTRA  # keep the scare word audible over its hit
if len(sys.argv)>1: C=[c for c in C if '/music/' in c['file'] or 'drone' in c['file']]
C.sort(key=lambda c:c['t'])
d=dict(duration=D,fps=30,out='../renders/audio' if len(sys.argv)<2 else '../cache/mus',cues=C)
if len(sys.argv)<2: d['voice']='../assets/vo/vo_mix.wav'
json.dump(d,open('cues.json' if len(sys.argv)<2 else '_mus.json','w'),ensure_ascii=False,indent=0)
print(len(C),'cues')
