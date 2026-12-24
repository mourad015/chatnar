import json, sys, os
from level_music import level, chain
# Reel 5 «البيت بلاش» sound: Epidemic score + effects. Times from plan/beats.json (final voice).
BJ=json.load(open('../plan/beats.json')); B=BJ['phrases']; SH=json.load(open('../plan/shots.json'))
b=lambda i:B[i]['start']; e=lambda i:B[i]['end']; wt=lambda i,k:B[i]['words'][min(k,len(B[i]['words'])-1)]['t']
D=float(open('../src/data.js').read().split('DURATION = ')[1].split(';')[0]); C=[]; FL=wt(0,5)+0.1; J0=b(11); J1=b(25)-0.3; J2=wt(26,3)
MUS=('es-i-cant','es-miasma','es-sleep','es-spiral')
def cue(t,f,g,**k):
    d=dict(t=round(max(0,t),3),file=('../assets/music/' if f.startswith(MUS) else '../assets/sfx/')+f,gain=g,align='start'); d.update(k); C.append(d)
G=json.load(open('music_gains.json')) if os.path.exists('music_gains.json') else {}
g=lambda k,v:G.get(k,v)
# ---- music
cue(0.0,'es-miasma.mp3',g('hook',-20),skip=120,dur=b(3)-0.1,fadein=0.3,fadeout=0.4)
cue(b(3),'es-spiral.mp3',g('post',-15),skip=15,dur=b(8)-b(3),fadein=0.5,fadeout=0.8)
cue(b(8),'es-i-cant-see.mp3',g('medina',-1),skip=0,dur=J0-0.3-b(8),fadein=1.0,fadeout=0.12)
cue(b(12),'es-miasma.mp3',g('keys',-15),skip=30,dur=b(20)-0.2-b(12),fadein=0.8,fadeout=0.3)
cue(b(12),'drone-deep.mp3',-27,skip=20,dur=b(20)-0.2-b(12),fadein=1.5,fadeout=0.3)
cue(b(20),'es-miasma.mp3',g('room',-9),skip=112,dur=e(24)-0.1-b(20),fadein=0.8,fadeout=0.12)
cue(J1+1.4,'es-i-cant-see.mp3',g('after',-22),skip=30,dur=b(27)-(J1+1.4),fadein=0.8,fadeout=0.6)
cue(b(27),'es-sleep-forever.mp3',g('vote',-19),skip=10,dur=D-b(27),fadein=1.5,fadeout=1.8)
# ---- transitions
for s in SH[1:]:
    t,tr=s['t'],s['tr']
    if tr.startswith('whip'): cue(t-0.2,'swish-bright.mp3',-26)
    elif tr=='zoom': cue(t-0.25,'swish-harsh.mp3',-27)
    elif tr=='flash': cue(t-0.05,'camera-flash.mp3',-26)
    elif tr in('cloth','fog'): cue(t-0.35,'whoosh-reverse.mp3',-27)
    elif tr=='dip': cue(t-0.1,'dark-thud.mp3',-25)
    elif tr=='slam': cue(t-0.03,'tr-boom-dark.mp3',-20)
# ---- the hook
cue(0.0,'es-hit-scary.mp3',-16,dur=1.4,fadeout=0.6); cue(1.0,'es-key-turn.mp3',-16); cue(1.5,'es-key-turn.mp3',-18)
cue(FL-0.02,'es-hit-loud.mp3',-10,dur=0.6,fadeout=0.3); cue(FL,'es-whisper-f.mp3',-20,dur=0.6,fadeout=0.2); cue(FL,'tr-boom-deep.mp3',-18)
cue(FL+0.2,'door-slam.mp3',-16,dur=1.0,fadeout=0.4); cue(b(2),'wind-eerie.mp3',-28,dur=e(2)-b(2),fadein=0.3,fadeout=0.4)
# ---- the post, your brain
cue(b(3),'msg-tone.mp3',-18); cue(wt(4,5),'pops.mp3',-23); cue(wt(4,12),'es-key-turn.mp3',-18); cue(wt(4,12),'es-whisper-swell.mp3',-26,dur=1.2,fadeout=0.3)
cue(b(7),'record-scratch.mp3',-19,dur=1.0,fadeout=0.2); cue(wt(7,5),'coins-drop.mp3',-24,dur=1.0,fadeout=0.3)
# ---- the medina, the old man
cue(b(8),'steps-stone.mp3',-22,dur=1.6,fadeout=0.3); cue(b(8),'wind-eerie.mp3',-27,dur=b(11)-b(8),fadein=0.5,fadeout=0.5)
cue(b(10)-0.1,'door-creak.mp3',-16,dur=1.6,fadeout=0.4)
cue(J0,'es-hit-scary.mp3',-11,dur=1.0,fadeout=0.4); cue(J0,'tr-boom-deep.mp3',-17); cue(J0+0.1,'es-whisper-swell.mp3',-24,dur=1.0,fadeout=0.4)
cue(wt(13,5),'es-fire.mp3',-18,dur=1.8,fadein=0.1,fadeout=0.5)
# ---- the keys, three nights
cue(wt(14,3),'coins-drop.mp3',-24,dur=0.8,fadeout=0.3); cue(wt(14,6),'es-key-turn.mp3',-18); cue(wt(15,3),'es-whisper-swell.mp3',-26,dur=1.2,fadeout=0.3)
cue(wt(16,3),'skin-rub.mp3',-19,dur=2.1,fadeout=0.5)
t=wt(17,3)
while t<e(17)+0.8: cue(t,'es-bells-small.mp3',-21,dur=0.5,fadeout=0.15); t+=0.62
cue(b(18),'heartbeat.mp3',-23,dur=e(19)-b(18),fadein=0.3,fadeout=0.3); cue(62.818,'es-key-turn.mp3',-13); cue(b(19),'es-creak-long.mp3',-16,dur=e(19)-b(19)+0.6,fadeout=0.4)
# ---- the room, the list
cue(b(20),'es-fire.mp3',-27,skip=10,dur=e(24)-0.1-b(20),fadein=0.6,fadeout=0.1); cue(wt(21,5),'es-whisper-swell.mp3',-24,dur=1.4,fadeout=0.4)
cue(b(22)+0.3,'pen-scribble.mp3',-21,dur=0.6,fadeout=0.2); cue(b(23)+0.3,'pen-scribble.mp3',-21,dur=0.6,fadeout=0.2); cue(b(24),'drips.mp3',-20,dur=e(24)-b(24),fadein=0.3,fadeout=0.1)
cue(J1,'es-hit-loud.mp3',-6,dur=0.8,fadeout=0.4); cue(J1+0.02,'js-evil-impact.mp3',-15); cue(J1,'drips.mp3',-14,dur=1.4,fadeout=0.5)
cue(J2,'es-hit-scary.mp3',-11,dur=1.0,fadeout=0.4); cue(J2,'tr-boom-dark.mp3',-15)
# ---- the choice
cue(wt(28,0)-0.3,'ding.mp3',-24); cue(b(29)-0.3,'ding.mp3',-24); cue(b(30)-0.35,'ding.mp3',-24)
cue(wt(28,4),'steps-stone.mp3',-24,dur=1.2,fadeout=0.3); cue(wt(29,2),'es-creak-long.mp3',-20,dur=1.6,fadeout=0.4); cue(wt(30,5),'pops.mp3',-19)
cue(e(32)+0.3,'es-hit-scary.mp3',-14,dur=1.6,fadeout=0.8)
EXTRA=float(os.environ.get('EXTRA','6'))
for c in C:
    if '/music/' not in c['file'] and any(j-0.1<=c['t']<=j+0.3 for j in [FL,J0,J1,J2]): c['gain']-=EXTRA  # keep the scare word audible over its hit
if len(sys.argv)>1: C=[c for c in C if '/music/' in c['file'] or 'drone' in c['file']]
C=chain(C)
C=[level(c) if '/music/' in c['file'] else c for c in C] # steady bed
C.sort(key=lambda c:c['t'])
d=dict(duration=D,fps=30,out='../renders/audio' if len(sys.argv)<2 else '../cache/mus',cues=C)
if len(sys.argv)<2: d['voice']='../assets/vo/vo_mix.wav'
json.dump(d,open('cues.json' if len(sys.argv)<2 else '_mus.json','w'),ensure_ascii=False,indent=0)
print(len(C),'cues')
