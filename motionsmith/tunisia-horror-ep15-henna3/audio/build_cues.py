import json, sys
# Reel 1 «الحنّانة 3» sound: Epidemic score + effects. Times from plan/beats.json (final voice).
BJ=json.load(open('../plan/beats.json')); B=BJ['phrases']; SH=json.load(open('../plan/shots.json'))
b=lambda i:B[i]['start']; e=lambda i:B[i]['end']; wt=lambda i,k:B[i]['words'][min(k,len(B[i]['words'])-1)]['t']
D=160.573; C=[]; FL=wt(0,4)+0.15; J1=b(21); J2=b(33); J3=b(38)
MUS=('es-i-cant','es-miasma','es-sleep','es-spiral')
def cue(t,f,g,**k):
    d=dict(t=round(max(0,t),3),file=('../assets/music/' if f.startswith(MUS) else '../assets/sfx/')+f,gain=g,align='start'); d.update(k); C.append(d)
# ---- music: ~17 LU under the voice, out before each scare
cue(0.0,'es-miasma.mp3',-20,skip=120,dur=b(3)-0.1,fadein=0.3,fadeout=0.4)                      # the hook, the lawyer
cue(b(3),'es-spiral.mp3',-10,skip=15,dur=b(6)-b(3),fadein=0.5,fadeout=0.8)                        # the recap
cue(b(6),'es-i-cant-see.mp3',-1,skip=0,dur=b(10)-b(6)+0.3,fadein=1.0,fadeout=0.5)               # the bed, the dent
cue(b(10),'es-spiral.mp3',-20,skip=60,dur=b(15)-b(10),fadein=0.5,fadeout=0.6)                     # Facebook, the Tunisian brain (dry)
cue(b(15),'es-miasma.mp3',-15,skip=30,dur=J1-0.55-b(15),fadein=0.8,fadeout=0.12)                 # the cemetery, the stairs, the waiting room
cue(J1+1.2,'es-i-cant-see.mp3',-8,skip=95,dur=J2-0.6-(J1+1.2),fadein=0.8,fadeout=0.12)          # the lawyer's terms, the blood test, the court
cue(J2+1.4,'es-miasma.mp3',-15,skip=112,dur=J3-0.65-(J2+1.4),fadein=0.6,fadeout=0.1)            # the verdict, the belly, the palm
cue(J3+1.3,'es-sleep-forever.mp3',-19,skip=10,dur=D-(J3+1.3),fadein=1.5,fadeout=1.8)             # the choice
cue(b(15),'drone-deep.mp3',-26,skip=20,dur=J1-0.55-b(15),fadein=1.5,fadeout=0.1)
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
cue(0.0,'es-hit-scary.mp3',-16,dur=1.4,fadeout=0.6); cue(0.0,'es-typewriter.mp3',-26,dur=1.2,fadeout=0.3)
cue(FL-0.02,'es-hit-loud.mp3',-9,dur=0.9,fadeout=0.4); cue(FL,'es-gavel-x3.mp3',-14,dur=0.45,fadeout=0.1); cue(FL,'tr-boom-deep.mp3',-16)
cue(b(1),'tr-boom-dark.mp3',-16); cue(b(1),'wind-eerie.mp3',-24,dur=1.0,fadeout=0.4)
cue(b(2),'es-whisper-swell.mp3',-22,dur=e(2)-b(2),fadein=0.2,fadeout=0.3)
# ---- recap
cue(wt(3,4),'pen-scribble.mp3',-18,dur=e(3)-wt(3,4)+0.3,fadeout=0.2); cue(wt(4,2),'pops.mp3',-16); cue(wt(4,2),'tr-boom-dark.mp3',-19); cue(wt(4,4),'crowd-gasp.mp3',-26,dur=1.0,fadeout=0.4)
cue(b(5),'es-typewriter.mp3',-24,dur=1.4,fadeout=0.3)
# ---- the bed
cue(b(6),'clock-tick.mp3',-27,dur=b(10)-b(6),fadein=0.5,fadeout=0.5)
cue(b(8),'es-creak-long.mp3',-18,skip=0.35,dur=e(8)-b(8),fadeout=0.4); cue(wt(8,2),'es-whisper-swell.mp3',-24,dur=1.6,fadein=0.3,fadeout=0.3)
cue(wt(9,3),'skin-rub.mp3',-18,dur=1.2,fadeout=0.3); cue(wt(9,5),'es-hit-scary.mp3',-13,dur=1.4,fadeout=0.6)
# ---- Facebook, the brain
cue(b(10),'typing.mp3',-23,dur=e(10)-b(10),fadeout=0.2); cue(b(11),'msg-tone.mp3',-19)
cue(b(13),'record-scratch.mp3',-20,dur=0.6,fadeout=0.15); cue(wt(13,2),'pops.mp3',-17); cue(b(14),'ding.mp3',-19)
cue(wt(14,6),'coins-drop.mp3',-18,dur=1.0,fadeout=0.3); cue(wt(14,6),'tr-boom-dark.mp3',-20); cue(wt(14,10),'paper-flip.mp3',-20)
# ---- the cemetery, the stairs
cue(b(15),'wind-eerie.mp3',-22,dur=b(16)-b(15),fadein=0.5,fadeout=0.5); cue(wt(15,3),'door-creak.mp3',-17,dur=1.8,fadeout=0.4)
cue(b(16),'steps-stone.mp3',-18,dur=e(16)-b(16)+0.4,fadeout=0.3); cue(b(16),'drips.mp3',-22,dur=e(16)-b(16)+0.4,fadeout=0.3)
# ---- the waiting room
cue(b(17),'es-crowd-walla.mp3',-30,dur=J1-0.55-b(17),fadein=0.4,fadeout=0.2)
cue(b(18),'newspaper.mp3',-19,dur=1.0,fadeout=0.3); cue(wt(18,2),'hooves-stone.mp3',-17,dur=1.0,fadeout=0.3)
cue(b(19),'drips.mp3',-20,skip=1,dur=e(19)-b(19),fadeout=0.3); cue(wt(19,4),'es-whisper-f.mp3',-26,skip=1,dur=2.0,fadeout=0.4)
cue(b(20),'es-typewriter.mp3',-17,dur=e(20)-b(20)+0.3,fadeout=0.2)
# ---- the stitched eyes: silence, hit
cue(J1,'es-hit-loud.mp3',-8,dur=1.6,fadeout=0.6); cue(J1,'es-bone-crack.mp3',-15,dur=0.8,fadeout=0.3); cue(J1+0.02,'js-evil-impact.mp3',-16)
cue(b(22),'paper-flip.mp3',-18); cue(wt(22,3),'es-typewriter.mp3',-26,skip=3,dur=2.0,fadeout=0.4)
cue(b(27),'clock-tick.mp3',-16,skip=2,dur=e(27)-b(27),fadeout=0.2); cue(b(27),'tr-boom-dark.mp3',-18); cue(b(28),'heartbeat.mp3',-16)
cue(b(29),'heartbeat.mp3',-15); cue(b(30),'paper-flip.mp3',-18); cue(wt(30,4),'dark-thud.mp3',-13); cue(wt(30,4),'es-hit-scary.mp3',-14,dur=1.2,fadeout=0.5)
# ---- the court
cue(b(31),'es-crowd-walla.mp3',-27,skip=20,dur=J2-0.4-b(31),fadein=0.4,fadeout=0.3); cue(wt(31,2),'es-gavel-x3.mp3',-14,dur=1.9)
cue(wt(32,7),'cup-saucer.mp3',-22)
cue(J2,'es-hit-loud.mp3',-8,dur=1.8,fadeout=0.7); cue(J2,'js-evil-impact.mp3',-14); cue(J2+0.04,'female-laugh.mp3',-20,dur=1.6,fadeout=0.5)
cue(wt(34,1)-0.02,'es-gavel-x3.mp3',-5,dur=0.45,fadeout=0.1); cue(wt(34,1),'tr-boom-deep.mp3',-15); cue(e(35)-0.12,'es-gavel-x3.mp3',-5,dur=0.45,fadeout=0.1); cue(e(35)-0.1,'tr-boom-deep.mp3',-15)
# ---- the belly, the palm
cue(b(36),'heartbeat.mp3',-14); cue(b(36)+0.9,'heartbeat.mp3',-13); cue(wt(36,2),'es-hit-scary.mp3',-12,dur=1.4,fadeout=0.6); cue(wt(36,2),'skin-rub.mp3',-18,dur=0.8,fadeout=0.2)
cue(b(37),'es-whisper-swell.mp3',-22,dur=e(37)-b(37),fadein=0.3,fadeout=0.1); cue(wt(37,2),'skin-rub.mp3',-20,dur=1.0,fadeout=0.3)
cue(J3,'es-hit-loud.mp3',-7,dur=2.0,fadeout=0.8); cue(J3,'es-bone-crack.mp3',-15,dur=0.9,fadeout=0.3); cue(J3+0.04,'scream-distorted.mp3',-19)
# ---- the choice
cue(b(39),'ding.mp3',-21); cue(b(40),'ding.mp3',-21); cue(b(41),'ding.mp3',-21); cue(b(42),'ding.mp3',-21)
cue(wt(41,7),'es-gavel-x3.mp3',-12,dur=0.45,fadeout=0.1); cue(wt(42,7),'skin-rub.mp3',-22,dur=0.8,fadeout=0.2)
cue(b(44),'crowd-gasp.mp3',-28,dur=1.0,fadeout=0.4); cue(e(44)+0.3,'es-hit-scary.mp3',-14,dur=1.6,fadeout=0.8)
import os
EXTRA=float(os.environ.get('EXTRA','5'))
for c in C:
    if '/music/' not in c['file'] and any(j-0.1<=c['t']<=j+0.3 for j in [FL,J1,J3]): c['gain']-=EXTRA  # keep the scare word audible over its hit
for c in C:  # QA pass 2: hit tails must not cover the next word
    f=c['file']
    if 'es-hit-loud' in f and abs(c['t']-J1)<0.15: c['dur']=0.75; c['fadeout']=0.35; c['gain']-=3
    if 'es-hit-loud' in f and abs(c['t']-J2)<0.1: c['gain']-=4; c['dur']=0.9; c['fadeout']=0.4
    if 'es-hit-loud' in f and abs(c['t']-FL)<0.1: c['gain']-=3
    if 'es-gavel' in f and abs(c['t']-wt(34,1))<0.2: c['gain']=-10
if len(sys.argv)>1: C=[c for c in C if '/music/' in c['file'] or 'drone' in c['file']]
C.sort(key=lambda c:c['t'])
d=dict(duration=D,fps=30,out='../renders/audio' if len(sys.argv)<2 else '../cache/mus',cues=C)
if len(sys.argv)<2: d['voice']='../assets/vo/vo_mix.wav'
json.dump(d,open('cues.json' if len(sys.argv)<2 else '_mus.json','w'),ensure_ascii=False,indent=0)
print(len(C),'cues')
