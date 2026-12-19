import json, sys
# Part 2 sound: Epidemic Sound score + effects. All times come from beats (voice with hook and designed silences).
BJ=json.load(open('../plan/beats.json')); B=BJ['phrases']; SH=json.load(open('../plan/shots.json'))
b=lambda i:B[i]['start']; e=lambda i:B[i]['end']; wt=lambda i,k:B[i]['words'][min(k,len(B[i]['words'])-1)]['t']
HOOK=BJ['hook']['H']; FL=2.95; D=166.785; C=[]
MUS=('es-i-cant','es-miasma','es-sleep','es-spiral','bed')
def cue(t,f,g,**k):
    d=dict(t=round(max(0,t),3),file=('../assets/music/' if f.startswith(MUS) else '../assets/sfx/')+f,gain=g,align='start'); d.update(k); C.append(d)
K=[wt(23,0),wt(23,1),wt(23,2)]; J1=wt(38,1); J2=b(44); J3=b(49); ANS=wt(16,1)

# ---------------- HOOK (0 - 3.65): his voice on the call, the whisper copies him from the wardrobe, the eye, black
cue(0.0,'es-hit-scary.mp3',-17,dur=1.4,fadeout=0.6)
cue(0.0,'es-old-ringtone.mp3',-24,skip=0.15,dur=0.9,fadeout=0.3)               # one last ring, cut by his voice
cue(0.2,'es-miasma.mp3',-26,skip=125,dur=FL-0.2,fadein=0.4,fadeout=0.05)
cue(1.0,'es-whisper-swell.mp3',-27,dur=FL-1.0,fadein=0.5,fadeout=0.05)
cue(FL-0.02,'es-hit-loud.mp3',-3,dur=0.9,fadeout=0.4); cue(FL,'es-bone-crack.mp3',-15,dur=0.6,fadeout=0.2); cue(FL,'tr-boom-deep.mp3',-13)
cue(FL+0.15,'es-creak-long.mp3',-18,skip=0.35,dur=0.5,fadeout=0.2)

# ---------------- MUSIC (Epidemic): about 17 LU under the voice, out before every scare
cue(b(0),'es-i-cant-see.mp3',-5,skip=95,dur=b(3)-b(0),fadein=0.5,fadeout=0.5)                 # the rule
cue(b(3),'es-spiral.mp3',-13,skip=15,dur=b(8)-b(3)+0.3,fadein=0.4,fadeout=0.8)                 # the recap
cue(b(8),'es-i-cant-see.mp3',-6.6,skip=0,dur=b(15)-b(8)+0.4,fadein=1.0,fadeout=0.4)
cue(b(15),'es-i-cant-see.mp3',-20.6,skip=b(15)-b(8),dur=K[0]-0.55-b(15),fadein=0.4,fadeout=0.15)            # the call; it swells when someone answers
cue(b(8),'drone-deep.mp3',-27,skip=10,dur=K[0]-0.55-b(8),fadein=1.5,fadeout=0.15)
cue(b(24),'es-miasma.mp3',-15,skip=30,dur=b(26)-b(24)+0.2,fadein=0.2,fadeout=0.4)              # grandma shouts
cue(b(26),'es-i-cant-see.mp3',-8,skip=95,dur=b(31)-b(26)+0.2,fadein=0.4,fadeout=0.5)           # the recording
cue(b(31),'es-spiral.mp3',-20.6,skip=98,dur=b(36)-b(31)+0.4,fadein=0.8,fadeout=1.2)              # she was guarding you
cue(b(36),'es-miasma.mp3',-15,skip=100,dur=J1-0.35-b(36),fadein=0.8,fadeout=0.1)               # the wardrobe opens
cue(J1+1.0,'es-miasma.mp3',-17,skip=112,dur=b(44)-0.75-(J1+1.0),fadein=0.8,fadeout=0.1)        # the feet, the louage, she speaks
cue(b(45),'drone-deep.mp3',-18,skip=80,dur=J3-0.7-b(45),fadein=0.8,fadeout=0.1)                # dark
cue(b(50),'es-sleep-forever.mp3',-19.7,skip=10,dur=D-b(50),fadein=1.5,fadeout=1.8)               # the choice

# ---------------- a soft sound on every designed transition (plain cuts stay clean)
for s in SH[1:]:
    t,tr=s['t'],s['tr']
    if t<HOOK: continue
    if tr.startswith('whip'): cue(t-0.2,'swish-bright.mp3',-26)
    elif tr=='zoom': cue(t-0.25,'swish-harsh.mp3',-27)
    elif tr=='flash': cue(t-0.05,'camera-flash.mp3',-26)
    elif tr in('cloth','fog'): cue(t-0.35,'whoosh-reverse.mp3',-27)
    elif tr=='glitch': cue(t-0.1,'glitch.mp3',-24)
    elif tr=='dip': cue(t-0.1,'dark-thud.mp3',-25)
    elif tr=='slam': cue(t-0.03,'tr-boom-dark.mp3',-20)

# ---------------- the story
cue(b(0),'es-ringback.mp3',-20,dur=wt(0,4)-b(0),fadeout=0.1)                                    # you are calling
for t in (wt(0,4),):  cue(t,'es-old-ringtone.mp3',-20,skip=3.95,dur=b(2)-t-0.1,fadeout=0.15)    # his ringtone, in your room
cue(wt(1,1),'tr-boom-dark.mp3',-18); cue(b(2),'pops.mp3',-20); cue(b(2)+0.1,'panic-breath.mp3',-27,dur=1.6,fadeout=0.5)
cue(wt(3,4),'msg-tone.mp3',-21); cue(wt(3,8),'wind-eerie.mp3',-28,skip=3,dur=1.2,fadeout=0.5)
for k in range(3): cue(wt(4,6)+k*0.35,'es-knock-wood.mp3',-13,skip=(0.0,0.2,0.4)[k],dur=0.19,fadeout=0.04)
cue(b(5),'camera-flash.mp3',-21); cue(wt(5,3),'door-creak.mp3',-20,dur=1.4,fadeout=0.4); cue(wt(6,2),'ding.mp3',-20)
cue(b(8)+0.2,'pops.mp3',-21); cue(wt(8,3),'es-ringback.mp3',-19,dur=b(10)-wt(8,3)-0.05,fadeout=0.08)   # in your ear
RT=wt(10,1)-0.25                                                                                   # the old ringtone answers from the wardrobe
cue(RT,'es-old-ringtone.mp3',-19,skip=0.0,dur=wt(10,5)-RT,fadeout=0.2)
cue(wt(10,5),'es-old-ringtone.mp3',-25,skip=3.95,dur=b(11)-wt(10,5),fadeout=0.2)                   # far, in the memory
cue(b(11),'es-old-ringtone.mp3',-18,skip=7.8,dur=b(12)-b(11),fadeout=0.25); cue(b(11),'es-vibrate.mp3',-22,dur=1.2,fadeout=0.3)
cue(b(12)+0.1,'wind-eerie.mp3',-27,skip=3,dur=1.2,fadeout=0.5); cue(wt(12,7),'newspaper.mp3',-24,dur=0.8,fadeout=0.2); cue(wt(13,5),'door-slide.mp3',-21,dur=1.0,fadeout=0.3)
cue(wt(14,3),'es-old-ringtone.mp3',-18,skip=3.95,dur=1.45,fadeout=0.2); cue(b(15),'es-old-ringtone.mp3',-17,skip=0.0,dur=wt(15,1)-b(15),fadeout=0.03)   # ...and it stops
cue(wt(15,1),'tinnitus.mp3',-30,dur=ANS-wt(15,1),fadein=0.2,fadeout=0.05)
cue(ANS,'pops.mp3',-15); cue(ANS,'tr-boom-deep.mp3',-14); cue(ANS,'drips.mp3',-22,dur=1.2,fadeout=0.4)   # someone picked up
cue(wt(17,2),'panic-breath.mp3',-22,dur=1.6,fadein=0.1,fadeout=0.4)                               # the heavy breath: in the phone...
cue(wt(17,5),'panic-breath.mp3',-20,skip=1.2,dur=e(17)-wt(17,5),fadein=0.2,fadeout=0.4)           # ...and behind the wardrobe door
cue(wt(20,2),'es-creak-long.mp3',-22,skip=0.35,dur=1.2,fadeout=0.5); cue(wt(20,6),'es-whisper-swell.mp3',-24,dur=b(21)-wt(20,6),fadein=0.4,fadeout=0.05)
cue(b(21),'es-hit-scary.mp3',-12,dur=1.8,fadeout=0.8); cue(b(21),'es-whisper-f.mp3',-26,skip=1,dur=2.0,fadeout=0.5)   # the whisper copies him
# the knocks come back, hard
cue(wt(22,2),'heartbeat.mp3',-18); cue(wt(22,2)+0.9,'heartbeat.mp3',-17)
for k in range(3): cue(K[k]-0.02,'es-fist-single.mp3',0,dur=0.5,fadeout=0.15); cue(K[k]-0.02,'tr-boom-deep.mp3',-7 if k==2 else -10)
cue(b(24)+0.3,'es-fist-knocks.mp3',-12,dur=1.2,fadeout=0.2)
cue(b(25)-0.05,'es-fist-knocks.mp3',-11,dur=1.6,fadeout=0.15); cue(wt(25,3)-0.05,'es-fist-single.mp3',-9,dur=0.5,fadeout=0.15); cue(b(25),'key-lock.mp3',-22,dur=1.5,fadeout=0.3)
cue(wt(25,5)+0.15,'es-hit-loud.mp3',-7,dur=1.2,fadeout=0.5); cue(wt(25,5)+0.15,'es-whisper-swell.mp3',-24,skip=1.2,dur=0.8,fadeout=0.3)   # in the mirror
# the recording, live, in the wardrobe
cue(wt(26,2),'msg-tone.mp3',-22); cue(wt(27,1),'es-whisper-f.mp3',-23,skip=3,dur=b(28)-wt(27,1),fadein=0.3,fadeout=0.3)
cue(b(28)+0.15,'msg-tone.mp3',-15); cue(b(28)+0.15,'es-vibrate.mp3',-21,dur=0.9,fadeout=0.3); cue(b(29)-0.05,'pops.mp3',-20)
cue(wt(29,2),'glitch.mp3',-22); cue(wt(30,8),'es-hit-scary.mp3',-15,dur=1.2,fadeout=0.5)
# you understand
cue(b(31),'tr-boom-dark.mp3',-17); cue(b(33)-0.3,'whoosh-reverse.mp3',-25); cue(wt(34,3),'candle-out.mp3',-24); cue(b(35),'es-whisper-swell.mp3',-28,dur=2.0,fadein=0.5,fadeout=0.6)
# the wardrobe opens
cue(b(36),'es-creak-long.mp3',-13,skip=0.3,dur=b(37)-b(36)+0.3,fadeout=0.5)
cue(wt(37,3),'drips.mp3',-20,dur=J1-wt(37,3)-0.3,fadein=0.3,fadeout=0.05)
cue(J1-1.95,'es-riser-strings.mp3',-21,skip=5.6-1.6,dur=1.6,fadein=0.2,fadeout=0.03)             # rise, 0.35 s silence, hit
cue(J1,'es-hit-loud.mp3',-2,dur=1.6,fadeout=0.6); cue(J1,'es-bone-crack.mp3',-10,dur=1.0,fadeout=0.3); cue(J1+0.02,'demon-screech.mp3',-20)
cue(wt(38,3),'drips.mp3',-18,skip=1,dur=b(40)-wt(38,3),fadeout=0.5); cue(wt(39,3)+0.5,'es-whisper-f.mp3',-28,skip=5,dur=1.0,fadeout=0.3)
cue(b(40),'van-engine.mp3',-26,dur=b(41)-b(40),fadein=0.3,fadeout=0.4); cue(wt(40,4),'drips.mp3',-22,skip=2,dur=1.1,fadeout=0.3)
cue(b(41),'steps-wet-tiles.mp3',-24,dur=1.3,fadeout=0.3); cue(wt(41,6),'es-hit-scary.mp3',-15,dur=1.2,fadeout=0.5)
cue(b(42),'steps-wet-tiles.mp3',-23,skip=1,dur=2.0,fadeout=0.4); cue(wt(42,6),'es-whisper-swell.mp3',-25,dur=1.2,fadeout=0.2)
cue(b(43),'es-whisper-f.mp3',-25,skip=6,dur=b(44)-0.75-b(43),fadein=0.3,fadeout=0.1)
# «وصلتي يا بنتي؟»: silence, then the face
cue(J2,'es-hit-loud.mp3',-1,dur=2.0,fadeout=0.8); cue(J2,'js-evil-impact.mp3',-8); cue(J2+0.02,'scream-distorted.mp3',-13); cue(J2+0.05,'es-hit-scary.mp3',-14,dur=1.6,fadeout=0.8)
cue(wt(45,1),'light-off.mp3',-12); cue(wt(45,1)+0.3,'tinnitus.mp3',-27,dur=b(46)-wt(45,1),fadein=0.3,fadeout=0.4)
cue(b(46),'heartbeat.mp3',-16); cue(b(46)+0.9,'heartbeat.mp3',-15); cue(b(46)+1.8,'heartbeat.mp3',-15)
cue(wt(47,2),'msg-tone.mp3',-13); cue(wt(47,2),'es-vibrate.mp3',-19,dur=1.0,fadeout=0.3); cue(wt(47,4),'tr-boom-dark.mp3',-17)
cue(J3-0.05,'pops.mp3',-18); cue(J3,'es-hit-scary.mp3',-9,dur=1.8,fadeout=0.8); cue(J3,'tr-boom-deep.mp3',-12)
cue(wt(50,2),'es-whisper-f.mp3',-25,skip=2,dur=1.2,fadeout=0.4); cue(b(50),'heartbeat.mp3',-15); cue(b(50)+0.9,'heartbeat.mp3',-14)
# the choice
cue(b(52),'ding.mp3',-21); cue(b(52)+0.6,'es-knock-wood.mp3',-14,skip=1.66,dur=0.17,fadeout=0.04); cue(b(53),'ding.mp3',-21); cue(wt(53,9),'drips.mp3',-22,dur=1.6,fadeout=0.4)
cue(wt(55,4),'msg-tone.mp3',-20); cue(wt(55,9),'msg-tone.mp3',-15); cue(wt(55,9),'es-vibrate.mp3',-20,dur=1.2,fadeout=0.3)
cue(e(55)+0.3,'es-hit-scary.mp3',-14,dur=1.6,fadeout=0.8)
if len(sys.argv)>1 and sys.argv[1]=='music': C=[c for c in C if '/music/' in c['file'] or 'drone' in c['file']]
C.sort(key=lambda c:c['t'])
out='../renders/audio' if len(sys.argv)<2 else '../cache/mus'
d=dict(duration=D,fps=30,out=out,cues=C)
if len(sys.argv)<2: d['voice']='../assets/vo/vo_mix.wav'
json.dump(d,open('cues.json' if len(sys.argv)<2 else '_mus.json','w'),ensure_ascii=False,indent=0)
print(len(C),'cues')
