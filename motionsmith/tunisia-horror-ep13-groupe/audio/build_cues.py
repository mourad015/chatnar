import json
# v2: Epidemic Sound score + effects, designed hook. All story times come from beats (shifted by HOOK).
BJ=json.load(open('../plan/beats.json')); B=BJ['phrases']; SH=json.load(open('../plan/shots.json'))
b=lambda i:B[i]['start']; e=lambda i:B[i]['end']; wt=lambda i,k:B[i]['words'][min(k,len(B[i]['words'])-1)]['t']
HOOK=BJ['hook']['H']; FLASH=wt(44,5)+0.43; D=150.756; C=[]
def cue(t,f,g,**k):
    d=dict(t=round(max(0,t),3),file=('../assets/music/' if f.startswith(('bed','es-i','es-m','es-s')) else '../assets/sfx/')+f,gain=g,align='start'); d.update(k); C.append(d)

# ---------------- HOOK (0 - 3.36): phone slams in, grandpa's warning, red flash, one knock, black
cue(0.0,'es-vibrate.mp3',-15,dur=1.1,fadeout=0.3)                 # the phone buzzes in your hand
cue(0.0,'msg-tone.mp3',-13)
cue(0.0,'es-hit-scary.mp3',-15,dur=1.6,fadeout=0.6)              # low hit under the first frame
cue(0.25,'es-miasma.mp3',-24,skip=125,dur=FLASH-0.25,fadein=0.4,fadeout=0.05)   # tension under his voice
cue(0.4,'es-whisper-swell.mp3',-25,dur=FLASH-0.4,fadein=0.6,fadeout=0.05)
cue(FLASH-0.02,'es-hit-loud.mp3',-3,dur=1.0,fadeout=0.4)          # the reversed feet flash
cue(FLASH,'es-bone-crack.mp3',-15,dur=0.7,fadeout=0.2)
cue(FLASH,'tr-boom-deep.mp3',-13)
cue(HOOK-0.5,'es-knock-wood.mp3',-7,dur=0.2,fadeout=0.03)         # one knock on your door
cue(HOOK-0.5,'tr-boom-dark.mp3',-16)
# then 0.3 s of black silence before the story

# ---------------- MUSIC (Epidemic): 16-20 LU under the voice, drops out at every scare
cue(b(0),'es-spiral.mp3',-9.5,skip=5,dur=b(9)-b(0)+0.4,fadein=0.6,fadeout=1.2)            # the family group, a memory that turns
cue(b(9),'es-i-cant-see.mp3',-13,skip=0,dur=b(23)-b(9)+0.2,fadein=1.0,fadeout=0.4)        # 03:33, the voice note
cue(b(9),'drone-deep.mp3',-25,skip=10,dur=b(23)-b(9),fadein=1.5,fadeout=0.4)
cue(b(23),'es-miasma.mp3',-12.5,skip=30,dur=wt(29,1)-b(23)-0.35,fadein=0.3,fadeout=0.25)   # knocks, bkhour, her voice
cue(b(30),'es-i-cant-see.mp3',-5,skip=95,dur=b(37)-b(30)-0.95,fadein=0.4,fadeout=0.1)   # dead numbers, she joins
cue(b(35),'drone-deep.mp3',-23,skip=80,dur=b(37)-b(35)-0.95,fadein=0.6,fadeout=0.1)
cue(wt(37,3),'es-sleep-forever.mp3',-16.5,skip=10,dur=D-wt(37,3),fadein=1.5,fadeout=1.8)   # the photo, the handle, the vote
cue(b(9),'clock-tick.mp3',-27,dur=b(13)-b(9),fadein=0.5,fadeout=0.5)                    # the room at night

# ---------------- a soft sound on every designed transition (plain cuts stay clean)
for s in SH[1:]:
    t,tr=s['t'],s['tr']
    if t<HOOK: continue
    if tr.startswith('whip'): cue(t-0.2,'swish-bright.mp3',-25)
    elif tr=='zoom': cue(t-0.25,'swish-harsh.mp3',-26)
    elif tr=='flash': cue(t-0.05,'camera-flash.mp3',-25)
    elif tr in('cloth','fog'): cue(t-0.35,'whoosh-reverse.mp3',-26)
    elif tr=='glitch': cue(t-0.1,'glitch.mp3',-23)
    elif tr=='dip': cue(t-0.1,'dark-thud.mp3',-24)
    elif tr=='red': cue(t-0.05,'tr-boom-dark.mp3',-21)
    elif tr=='slam': cue(t-0.03,'tr-boom-dark.mp3',-19)

# ---------------- the story
cue(b(0)+0.02,'msg-tone.mp3',-16); cue(b(0)+0.05,'es-vibrate.mp3',-21,dur=1.3,fadeout=0.3)
cue(b(1)+0.1,'msg-tone.mp3',-19); cue(b(3)+0.2,'wind-eerie.mp3',-27,skip=3,dur=3.2,fadein=0.3,fadeout=0.8)
cue(b(5)+0.3,'msg-tone.mp3',-23); cue(b(6)+0.3,'msg-tone.mp3',-23); cue(wt(7,7),'pops.mp3',-23)
cue(b(9)+0.1,'es-vibrate.mp3',-19,dur=1.4,fadeout=0.3); cue(b(11)+0.1,'msg-tone.mp3',-16); cue(b(12)+0.15,'pops.mp3',-19)
cue(b(14),'panic-breath.mp3',-25,dur=3.0,fadein=0.2,fadeout=0.6)                     # his breath, close to the mic
cue(wt(17,4)-0.6,'es-whisper-swell.mp3',-26,dur=1.2,fadein=0.3,fadeout=0.2)
cue(wt(17,8),'tr-boom-dark.mp3',-18); cue(b(18),'es-whisper-f.mp3',-28,skip=1,dur=2.8,fadein=0.3,fadeout=0.6)
cue(b(19)+0.2,'typing.mp3',-22,dur=1.4,fadeout=0.2); cue(b(20)+0.05,'msg-tone.mp3',-19)
cue(b(21),'typing.mp3',-23,dur=e(21)-b(21),fadein=0.3,fadeout=0.3); cue(b(21)+1.6,'typing.mp3',-25,skip=2,dur=e(21)-b(21)-1.6,fadeout=0.3)
cue(e(22)-0.3,'tinnitus.mp3',-29,dur=b(24)-e(22)+0.3,fadein=0.5,fadeout=0.05)          # nobody sends: silence rings
for k,sk in zip(range(3),(0.0,0.20,0.40)):                                              # tak... tak... tak (real wood knocks)
    cue(wt(24,k)-0.02,'es-knock-wood.mp3',-6,skip=sk,dur=0.19,fadeout=0.04)
cue(b(24)-0.03,'tr-boom-deep.mp3',-16)
cue(b(25)+0.25,'es-knock-wood.mp3',-14,skip=1.66,dur=0.17,fadeout=0.04)
cue(b(26),'candle-out.mp3',-23); cue(b(26)+0.2,'es-whisper-f.mp3',-27,skip=4,dur=2.6,fadein=0.3,fadeout=0.5)   # the bkhour comes in
cue(wt(27,5),'cup-saucer.mp3',-25); cue(e(27)-0.3,'heartbeat.mp3',-17); cue(e(27)+0.9,'heartbeat.mp3',-16)
cue(wt(28,6),'steps-wet-tiles.mp3',-23,dur=0.8,fadeout=0.2)
tj=wt(29,1)                                                                             # the reversed feet
cue(tj-2.0,'es-riser-strings.mp3',-21,skip=5.6-1.65,dur=1.65,fadein=0.2,fadeout=0.03)   # rise, 0.35 s silence, hit
cue(tj,'es-hit-loud.mp3',-2,dur=1.6,fadeout=0.6); cue(tj,'es-bone-crack.mp3',-9,dur=1.0,fadeout=0.3); cue(tj+0.02,'demon-screech.mp3',-19)
cue(b(30)+0.05,'msg-tone.mp3',-15); cue(b(30)+0.05,'es-vibrate.mp3',-18,dur=1.3,fadeout=0.3); cue(b(31),'pops.mp3',-19)
cue(b(32)+0.2,'msg-tone.mp3',-16); cue(b(33)-0.1,'glitch.mp3',-21); cue(b(33),'es-whisper-f.mp3',-28,skip=6,dur=2.6,fadeout=0.5)
cue(b(34)+0.1,'es-knock-wood.mp3',-12,skip=1.84,dur=0.18,fadeout=0.04)                   # the last knock, then nothing
cue(b(35),'tr-boom-dark.mp3',-17); cue(wt(35,1),'join-chime.mp3',-15)
cue(b(36)+0.2,'camera-flash.mp3',-22)
jp=b(37)                                                                                # the photo: the main scare
cue(jp,'es-hit-loud.mp3',-1,dur=2.2,fadeout=0.8); cue(jp,'js-evil-impact.mp3',-7); cue(jp+0.02,'scream-distorted.mp3',-11); cue(jp+0.05,'es-hit-scary.mp3',-14,dur=2.0,fadeout=0.8)
cue(b(39),'swish-harsh.mp3',-21); cue(b(40)+0.3,'door-creak.mp3',-15,dur=3.0,fadeout=0.6); cue(b(40)+0.3,'heartbeat.mp3',-15); cue(b(40)+1.3,'heartbeat.mp3',-14)
cue(b(40)+0.5,'es-whisper-f.mp3',-29,skip=2,dur=2.4,fadeout=0.6)
cue(wt(41,2),'ding.mp3',-21); cue(b(42),'ding.mp3',-21)
cue(b(43),'ringtone.mp3',-17,dur=4.3,fadeout=0.2); cue(b(43)+4.3,'ringtone.mp3',-19,dur=2.4,fadeout=1.2); cue(b(43),'es-vibrate.mp3',-20,dur=5.0,fadeout=0.5)
cue(e(43)+0.3,'es-hit-scary.mp3',-14,dur=1.6,fadeout=0.8)
C.sort(key=lambda c:c['t'])
json.dump(dict(duration=D,fps=30,out='../renders/audio',voice='../assets/vo/vo_v4.wav',cues=C),open('cues.json','w'),ensure_ascii=False,indent=0)
print(len(C),'cues')
