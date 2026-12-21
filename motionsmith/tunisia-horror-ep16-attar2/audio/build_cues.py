import json, sys
# Reel 2 «جلب الحبيب 2» sound: Epidemic score + effects. Times from plan/beats.json (final voice).
BJ=json.load(open('../plan/beats.json')); B=BJ['phrases']; SH=json.load(open('../plan/shots.json'))
b=lambda i:B[i]['start']; e=lambda i:B[i]['end']; wt=lambda i,k:B[i]['words'][min(k,len(B[i]['words'])-1)]['t']
D=154.457; C=[]; FL=wt(0,5)+0.25; J1=wt(12,2); J0=wt(29,3); J2=wt(35,3)
MUS=('es-i-cant','es-miasma','es-sleep','es-spiral')
def cue(t,f,g,**k):
    d=dict(t=round(max(0,t),3),file=('../assets/music/' if f.startswith(MUS) else '../assets/sfx/')+f,gain=g,align='start'); d.update(k); C.append(d)
# ---- music
cue(0.0,'es-miasma.mp3',-20,skip=120,dur=b(3)-0.1,fadein=0.3,fadeout=0.4)                  # the hook
cue(b(3),'es-spiral.mp3',-13.5,skip=15,dur=b(6)-b(3),fadein=0.5,fadeout=0.8)                   # the recap
cue(b(6),'es-i-cant-see.mp3',-1,skip=0,dur=J1-0.5-b(6),fadein=1.0,fadeout=0.12)             # the neighbour's son
cue(J1+1.4,'es-spiral.mp3',-20,skip=60,dur=b(17)-(J1+1.4),fadein=0.6,fadeout=0.6)          # the morning, the souk
cue(b(17),'es-miasma.mp3',-15,skip=30,dur=J0-0.3-b(17),fadein=0.8,fadeout=0.12)             # the attar
cue(b(30),'es-i-cant-see.mp3',-8,skip=95,dur=J2-0.6-b(30),fadein=0.6,fadeout=0.12)          # home, the mirror
cue(J2+1.4,'es-sleep-forever.mp3',-19,skip=10,dur=D-(J2+1.4),fadein=1.5,fadeout=1.8)        # the choice
cue(b(17),'drone-deep.mp3',-27,skip=20,dur=J0-0.3-b(17),fadein=1.5,fadeout=0.1)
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
cue(0.0,'es-hit-scary.mp3',-16,dur=1.4,fadeout=0.6); cue(0.0,'es-fire.mp3',-28,dur=FL,fadein=0.2,fadeout=0.1)
cue(FL-0.02,'es-hit-loud.mp3',-9,dur=0.9,fadeout=0.4); cue(FL,'es-whisper-f.mp3',-18,dur=0.6,fadeout=0.2); cue(FL,'tr-boom-deep.mp3',-16)
cue(b(1),'tr-boom-dark.mp3',-16); cue(b(2),'ding.mp3',-18); cue(b(2)+0.2,'pops.mp3',-20)
# ---- recap
cue(b(3),'es-lighter.mp3',-12); cue(b(3)+0.1,'es-fire.mp3',-20,skip=3,dur=b(4)-b(3),fadein=0.3,fadeout=0.4)
for k in (6,7,8): cue(wt(3,k),'es-whisper-swell.mp3',-26,dur=0.7,fadeout=0.2)
cue(b(4),'es-crowd-walla.mp3',-30,dur=b(6)-b(4),fadein=0.5,fadeout=0.4); cue(wt(5,2),'pops.mp3',-16); cue(wt(5,2),'tr-boom-dark.mp3',-19)
# ---- the neighbour's son
cue(b(6),'door-creak.mp3',-18,dur=1.4,fadeout=0.4); cue(b(7),'brake-stop.mp3',-26,dur=1.0,fadeout=0.3); cue(wt(7,4),'ding.mp3',-20); cue(wt(7,5),'ding.mp3',-19)
cue(b(8),'steps-stone.mp3',-22,dur=1.2,fadeout=0.3); cue(b(9),'clock-tick.mp3',-28,dur=b(12)-b(9),fadein=0.4,fadeout=0.2)
cue(b(10),'typing.mp3',-23,dur=e(10)-b(10),fadeout=0.2)
cue(b(11),'coffee-pour.mp3',-20,dur=1.2,fadeout=0.3); cue(wt(11,2),'pour-bowl.mp3',-24,dur=1.0,fadeout=0.3); cue(wt(11,3),'es-hit-scary.mp3',-17,dur=1.0,fadeout=0.4)
cue(J1,'es-hit-loud.mp3',-8,dur=1.6,fadeout=0.6); cue(J1+0.02,'js-evil-impact.mp3',-15); cue(J1,'es-bone-crack.mp3',-16,dur=0.6,fadeout=0.2)
# ---- the morning, the souk
cue(b(13),'es-crowd-walla.mp3',-30,skip=10,dur=b(15)-b(13),fadein=0.4,fadeout=0.4); cue(b(14),'msg-tone.mp3',-17)
cue(b(15),'cafe-walla.mp3',-26,dur=b(17)-b(15),fadein=0.5,fadeout=0.4); cue(b(15),'steps-stone.mp3',-24,dur=1.6,fadeout=0.3)
cue(wt(16,7),'snake-hiss.mp3',-19,dur=0.9,fadeout=0.3); cue(wt(16,7),'tr-boom-dark.mp3',-18)
# ---- the attar
cue(b(17),'newspaper.mp3',-18,dur=1.0,fadeout=0.3); cue(b(17),'es-fire.mp3',-30,skip=10,dur=J0-0.3-b(17),fadein=0.5,fadeout=0.1)
cue(wt(18,8),'tr-boom-dark.mp3',-17); cue(b(22),'newspaper.mp3',-16,skip=0.5,dur=0.9,fadeout=0.3); cue(wt(22,2),'es-hit-scary.mp3',-14,dur=1.2,fadeout=0.5)
cue(wt(25,3),'es-fire.mp3',-18,dur=1.6,fadein=0.2,fadeout=0.4); cue(wt(25,8),'es-lighter.mp3',-8)
cue(b(26),'female-laugh.mp3',-30,dur=1.4,fadeout=0.4); cue(b(27),'es-whisper-swell.mp3',-24,dur=1.4,fadein=0.3,fadeout=0.3)
cue(J0,'es-hit-loud.mp3',-10,dur=1.4,fadeout=0.6); cue(J0,'tr-boom-deep.mp3',-15)
# ---- home, the mirror
cue(b(30),'steps-stone.mp3',-22,dur=1.2,fadeout=0.3); cue(b(31),'wind-eerie.mp3',-24,dur=e(31)-b(31),fadein=0.3,fadeout=0.4)
cue(b(32),'es-fire.mp3',-28,skip=20,dur=J2-0.6-b(32),fadein=0.6,fadeout=0.1); cue(wt(33,2),'skin-rub.mp3',-18,dur=e(33)-wt(33,2)+1.0,fadeout=0.3); cue(b(34),'es-whisper-f.mp3',-22,skip=3,dur=e(34)-b(34),fadein=0.2,fadeout=0.3)
cue(J2,'es-hit-loud.mp3',-7,dur=2.0,fadeout=0.8); cue(J2,'es-bone-crack.mp3',-15,dur=0.9,fadeout=0.3); cue(J2+0.03,'scream-distorted.mp3',-19)
# ---- the choice
cue(wt(36,1),'ding.mp3',-21); cue(b(37),'ding.mp3',-21); cue(b(38),'ding.mp3',-21); cue(wt(38,4),'es-lighter.mp3',-10); cue(wt(38,6),'es-fire.mp3',-18,dur=2.0,fadein=0.2,fadeout=0.4)
cue(wt(38,9),'es-crowd-walla.mp3',-26,dur=2.0,fadein=0.3,fadeout=0.5); cue(e(40)+0.3,'es-hit-scary.mp3',-14,dur=1.6,fadeout=0.8)
import os
EXTRA=float(os.environ.get('EXTRA','8'))
for c in C:
    if '/music/' not in c['file'] and any(j-0.1<=c['t']<=j+0.3 for j in [FL,J1,J0,J2]): c['gain']-=EXTRA  # keep the scare word audible over its hit
for c in C:  # QA pass 2
    f=c['file']
    if 'es-hit-loud' in f and abs(c['t']-FL)<0.1: c['gain']-=4; c['dur']=0.6; c['fadeout']=0.3
    if 'es-hit-loud' in f and (abs(c['t']-J1)<0.1 or abs(c['t']-J2)<0.1): c['gain']-=3
    if 'tr-boom-deep' in f and abs(c['t']-FL)<0.1: c['gain']-=5
if len(sys.argv)>1: C=[c for c in C if '/music/' in c['file'] or 'drone' in c['file']]
C.sort(key=lambda c:c['t'])
d=dict(duration=D,fps=30,out='../renders/audio' if len(sys.argv)<2 else '../cache/mus',cues=C)
if len(sys.argv)<2: d['voice']='../assets/vo/vo_mix.wav'
json.dump(d,open('cues.json' if len(sys.argv)<2 else '_mus.json','w'),ensure_ascii=False,indent=0)
print(len(C),'cues')
