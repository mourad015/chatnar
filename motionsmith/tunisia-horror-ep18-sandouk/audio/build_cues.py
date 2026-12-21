import json, sys
# Reel 4 «صندوق العروسة» sound: Epidemic score + effects. Times from plan/beats.json (final voice).
BJ=json.load(open('../plan/beats.json')); B=BJ['phrases']; SH=json.load(open('../plan/shots.json'))
b=lambda i:B[i]['start']; e=lambda i:B[i]['end']; wt=lambda i,k:B[i]['words'][min(k,len(B[i]['words'])-1)]['t']
D=160.22; C=[]; FL=wt(0,6)+0.1; J0=b(11); JL=wt(19,0); J1=wt(23,4); J2=wt(33,3)
MUS=('es-i-cant','es-miasma','es-sleep','es-spiral')
def cue(t,f,g,**k):
    d=dict(t=round(max(0,t),3),file=('../assets/music/' if f.startswith(MUS) else '../assets/sfx/')+f,gain=g,align='start'); d.update(k); C.append(d)
# ---- music
cue(0.0,'es-miasma.mp3',-20,skip=120,dur=b(3)-0.1,fadein=0.3,fadeout=0.4)                   # the hook
cue(b(3),'es-spiral.mp3',-15,skip=15,dur=b(8)-b(3),fadein=0.5,fadeout=0.8)                     # the post, your Tunisian brain
cue(b(8),'es-i-cant-see.mp3',-1,skip=0,dur=J0-0.3-b(8),fadein=1.0,fadeout=0.12)              # 11 pm, the medina
cue(b(12),'es-miasma.mp3',-15,skip=30,dur=b(20)-0.2-b(12),fadein=0.8,fadeout=0.3)             # the chest, the anklet
cue(b(12),'drone-deep.mp3',-27,skip=20,dur=b(20)-0.2-b(12),fadein=1.5,fadeout=0.3)
cue(b(20)+0.6,'es-i-cant-see.mp3',-9,skip=95,dur=J1-0.5-b(20)-0.6,fadein=0.8,fadeout=0.12)   # the night corridor
cue(b(24),'es-sleep-forever.mp3',-23,skip=40,dur=b(31)-b(24),fadein=1.2,fadeout=1.0)          # morning, mum on the phone
cue(b(31),'es-miasma.mp3',-14,skip=60,dur=J2-0.4-b(31),fadein=0.8,fadeout=0.12)               # the mirror
cue(J2+1.4,'es-i-cant-see.mp3',-22,skip=140,dur=b(37)-(J2+1.4),fadein=0.8,fadeout=0.6)         # her voice
cue(b(37),'es-sleep-forever.mp3',-19,skip=10,dur=D-b(37),fadein=1.5,fadeout=1.8)              # the choice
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
cue(0.0,'es-hit-scary.mp3',-16,dur=1.4,fadeout=0.6); cue(0.6,'es-chest-creak.mp3',-18,dur=FL-0.6,fadein=0.2,fadeout=0.1)
cue(FL-0.02,'es-hit-loud.mp3',-9,dur=0.9,fadeout=0.4); cue(FL,'es-whisper-f.mp3',-18,dur=0.6,fadeout=0.2); cue(FL,'tr-boom-deep.mp3',-16)
cue(FL+0.2,'door-slam.mp3',-15,dur=1.0,fadeout=0.4); cue(b(1)+0.3,'coins-drop.mp3',-22,dur=1.2,fadeout=0.4); cue(b(2),'es-whisper-swell.mp3',-26,dur=1.2,fadeout=0.3)
# ---- the post, your brain
cue(b(3),'msg-tone.mp3',-18); cue(wt(4,6),'es-bells-small.mp3',-22,dur=1.2,fadeout=0.4); cue(wt(4,8),'pops.mp3',-19); cue(wt(4,12),'wind-eerie.mp3',-28,dur=1.6,fadein=0.3,fadeout=0.5)
cue(b(7),'record-scratch.mp3',-19); cue(wt(7,1),'pen-scribble.mp3',-23,dur=e(7)-wt(7,1),fadeout=0.3); cue(wt(7,5),'coins-drop.mp3',-24,dur=1.0,fadeout=0.3)
# ---- 11 pm, the medina
cue(b(8),'clock-tick.mp3',-24,dur=2.0,fadeout=0.3); cue(b(8),'wind-eerie.mp3',-27,dur=b(10)-b(8),fadein=0.5,fadeout=0.5); cue(wt(8,3),'steps-stone.mp3',-22,dur=1.6,fadeout=0.3)
cue(b(9)-0.1,'es-knock-wood.mp3',-18,dur=1.2,fadeout=0.3); cue(wt(9,1),'door-creak.mp3',-16,dur=1.6,fadeout=0.4)
cue(J0,'es-hit-scary.mp3',-9,dur=1.4,fadeout=0.5); cue(J0,'tr-boom-deep.mp3',-17); cue(J0+0.1,'es-whisper-swell.mp3',-22,dur=1.2,fadeout=0.4)
# ---- the chest, the anklet
cue(wt(13,2),'key-lock.mp3',-15); cue(b(14),'es-chest-creak.mp3',-14,dur=2.0,fadeout=0.5); cue(b(15),'es-whisper-swell.mp3',-26,dur=1.4,fadeout=0.3)
cue(wt(15,2),'es-fire.mp3',-17,dur=e(15)-wt(15,2)+0.6,fadein=0.1,fadeout=0.4)
cue(b(16),'paper-flip.mp3',-24); cue(wt(16,3),'es-bells-small.mp3',-20,dur=1.2,fadeout=0.4); cue(wt(16,5),'cup-saucer.mp3',-25)
cue(b(17),'paper-flip.mp3',-22); cue(wt(17,3),'es-hit-scary.mp3',-15,dur=1.2,fadeout=0.5); cue(wt(17,5),'skin-rub.mp3',-18,dur=1.2,fadeout=0.3)
cue(b(18),'es-bells-small.mp3',-22,dur=1.2,fadeout=0.4); cue(JL,'key-lock.mp3',-9); cue(JL,'tr-boom-dark.mp3',-14); cue(JL+0.02,'es-hit-scary.mp3',-15,dur=1.0,fadeout=0.4)
# ---- the night corridor
cue(b(20)-0.1,'tinnitus.mp3',-32,dur=1.4,fadeout=0.6)
t=b(21)
while t<e(21)+0.8: cue(t,'es-bells-small.mp3',-21,dur=0.5,fadeout=0.15); t+=0.62
cue(b(21),'steps-stone.mp3',-27,dur=e(21)-b(21)+0.8,fadeout=0.3); cue(b(22),'heartbeat.mp3',-22,dur=J1-b(22),fadein=0.3,fadeout=0.05)
cue(wt(23,2),'es-bells-small.mp3',-17,dur=0.5,fadeout=0.15); cue(wt(23,3),'es-bells-small.mp3',-14,dur=0.5,fadeout=0.15)
cue(J1,'es-hit-loud.mp3',-8,dur=1.6,fadeout=0.6); cue(J1+0.02,'js-evil-impact.mp3',-15); cue(J1,'es-bells-small.mp3',-10,dur=0.8,fadeout=0.3)
# ---- morning, mum
cue(wt(24,1),'whoosh-reverse.mp3',-24); cue(b(26),'msg-tone.mp3',-18); cue(b(27),'ringtone.mp3',-21,dur=1.6,fadeout=0.4)
cue(wt(29,3),'es-fire.mp3',-18,dur=2.6,fadein=0.2,fadeout=0.6); cue(wt(29,7),'tr-boom-dark.mp3',-16); cue(b(30),'wind-eerie.mp3',-26,dur=b(31)-b(30),fadein=0.4,fadeout=0.4)
# ---- the mirror
cue(b(31),'cup-saucer.mp3',-24); cue(b(33),'heartbeat.mp3',-22,dur=J2-b(33),fadein=0.3,fadeout=0.05)
cue(J2,'es-hit-loud.mp3',-7,dur=2.0,fadeout=0.8); cue(J2,'es-bone-crack.mp3',-15,dur=0.9,fadeout=0.3); cue(J2+0.03,'scream-distorted.mp3',-19)
cue(b(35),'es-fire.mp3',-18,dur=e(35)-b(35)+0.5,fadein=0.1,fadeout=0.4); cue(b(36),'es-whisper-f.mp3',-25,skip=3,dur=e(36)-b(36),fadein=0.2,fadeout=0.3)
# ---- the choice
cue(wt(37,1),'ding.mp3',-21); cue(b(38),'ding.mp3',-21); cue(b(39),'ding.mp3',-21); cue(b(40),'ding.mp3',-21)
cue(wt(38,5),'wind-eerie.mp3',-26,dur=2.4,fadein=0.3,fadeout=0.6); cue(wt(39,1),'msg-tone.mp3',-20); cue(wt(39,7),'es-knock-wood.mp3',-21,dur=1.0,fadeout=0.3)
cue(wt(40,1),'wedding-cheer.mp3',-23,dur=1.8,fadein=0.1,fadeout=0.6); cue(wt(40,6),'pops.mp3',-18)
cue(e(42)+0.3,'es-hit-scary.mp3',-14,dur=1.6,fadeout=0.8)
import os
EXTRA=float(os.environ.get('EXTRA','8'))
for c in C:
    if '/music/' not in c['file'] and any(j-0.1<=c['t']<=j+0.3 for j in [FL,J0,JL,J1,J2]): c['gain']-=EXTRA  # keep the scare word audible over its hit
for c in C:  # QA pass 2
    f=c['file']
    if 'es-hit-loud' in f and abs(c['t']-FL)<0.1: c['gain']-=3; c['dur']=0.6; c['fadeout']=0.3
    if 'es-hit-scary' in f and abs(c['t']-wt(17,3))<0.1: c['gain']-=4
    if abs(c['t']-J2)<0.1 and ('es-hit-loud' in f or 'scream' in f or 'bone' in f): c['gain']-=3; c['dur']=min(c.get('dur') or 9,1.0); c['fadeout']=0.5
if len(sys.argv)>1: C=[c for c in C if '/music/' in c['file'] or 'drone' in c['file']]
C.sort(key=lambda c:c['t'])
d=dict(duration=D,fps=30,out='../renders/audio' if len(sys.argv)<2 else '../cache/mus',cues=C)
if len(sys.argv)<2: d['voice']='../assets/vo/vo_mix.wav'
json.dump(d,open('cues.json' if len(sys.argv)<2 else '_mus.json','w'),ensure_ascii=False,indent=0)
print(len(C),'cues')
