import json
B=json.load(open('../plan/beats.json'))['phrases']; SH=json.load(open('../plan/shots.json'))
b=lambda i:B[i]['start']; e=lambda i:B[i]['end']; wt=lambda i,k:B[i]['words'][min(k,len(B[i]['words'])-1)]['t']
D=147.4; C=[]
def cue(t,f,g,**k):
    d=dict(t=round(max(0,t),3),file=('../assets/music/' if f.startswith('bed') else '../assets/sfx/')+f,gain=g,align='start'); d.update(k); C.append(d)
# beds: music stays 16-20 LU under the voice; it drops out for every scare
cue(0,'bed4.wav',-21,dur=b(4)-0.2,fadein=0.3,fadeout=0.6)
cue(b(4),'bed2.wav',-22,dur=b(9)-b(4),fadein=0.8,fadeout=0.8)             # the family group, a memory
cue(b(9),'drone-deep.mp3',-20,skip=10,dur=b(23)-b(9),fadein=1.0,fadeout=0.4)
cue(b(13),'bed1.wav',-23,dur=b(19)-b(13),fadein=1.0,fadeout=0.8)
cue(b(19),'bed5.wav',-22,dur=b(23)-b(19)+0.3,fadein=0.6,fadeout=0.3)
cue(b(25),'drone-deep.mp3',-19,skip=40,dur=wt(29,1)-b(25)-0.4,fadein=0.6,fadeout=0.3)
cue(b(26),'wind-eerie.mp3',-24,dur=wt(29,1)-b(26)-0.5,fadein=1.0,fadeout=0.4)
cue(b(30),'bed4.wav',-21,dur=b(34)-b(30),fadein=0.4,fadeout=0.3)
cue(b(35),'drone-deep.mp3',-19,skip=80,dur=b(37)-b(35)-0.95,fadein=0.6,fadeout=0.1)
cue(wt(37,3),'bed5.wav',-21,dur=b(41)-wt(37,3),fadein=1.5,fadeout=0.5)
cue(b(41),'drone-deep.mp3',-19,skip=110,dur=D-b(41),fadein=0.6,fadeout=1.5)
cue(b(9),'clock-tick.mp3',-27,dur=b(13)-b(9),fadein=0.5,fadeout=0.5)   # the room at night
# a soft sound on every designed transition (plain cuts stay clean)
for s in SH[1:]:
    t,tr=s['t'],s['tr']
    if tr.startswith('whip'): cue(t-0.2,'swish-bright.mp3',-24)
    elif tr=='zoom': cue(t-0.25,'swish-harsh.mp3',-25)
    elif tr=='flash': cue(t-0.05,'camera-flash.mp3',-24)
    elif tr=='cloth': cue(t-0.3,'whoosh-reverse.mp3',-25)
    elif tr=='fog': cue(t-0.4,'whoosh-reverse.mp3',-25)
    elif tr=='glitch': cue(t-0.1,'glitch.mp3',-22)
    elif tr=='dip': cue(t-0.1,'dark-thud.mp3',-23)
    elif tr=='red': cue(t-0.05,'tr-boom-dark.mp3',-20)
    elif tr=='slam': cue(t-0.03,'tr-boom-dark.mp3',-18)
# the story
cue(0.02,'msg-tone.mp3',-14); cue(0.05,'phone-vibrate.mp3',-20,dur=1.6,fadeout=0.3); cue(0.1,'tr-boom-deep.mp3',-16)
cue(b(1)+0.1,'msg-tone.mp3',-18); cue(b(3)+0.2,'wind-eerie.mp3',-26,skip=3,dur=3.2,fadein=0.3,fadeout=0.8)
cue(b(5)+0.3,'msg-tone.mp3',-22); cue(b(6)+0.3,'msg-tone.mp3',-22); cue(wt(7,7),'pops.mp3',-22)
cue(b(9)+0.1,'phone-vibrate.mp3',-19,dur=1.4,fadeout=0.3); cue(b(11)+0.1,'msg-tone.mp3',-15); cue(b(12)+0.15,'pops.mp3',-18)
cue(b(14),'panic-breath.mp3',-24,dur=3.0,fadein=0.2,fadeout=0.6)          # his breath, close to the mic
cue(wt(17,8),'tr-boom-dark.mp3',-17); cue(b(18),'ghost-whispers.mp3',-27,skip=2,dur=2.6,fadeout=0.6)
cue(b(19)+0.2,'typing.mp3',-21,dur=1.4,fadeout=0.2); cue(b(20)+0.05,'msg-tone.mp3',-18)
cue(b(21),'typing.mp3',-22,dur=e(21)-b(21),fadein=0.3,fadeout=0.3); cue(b(21)+1.6,'typing.mp3',-24,skip=2,dur=e(21)-b(21)-1.6,fadeout=0.3)
cue(e(22)-0.3,'tinnitus.mp3',-28,dur=b(24)-e(22)+0.3,fadein=0.5,fadeout=0.05)  # nobody sends: silence rings
for t in [b(24), wt(24,1), wt(24,2)]: cue(t-0.03,'door-knock.mp3',-9,dur=0.45,fadeout=0.1)
cue(b(24)-0.03,'tr-boom-deep.mp3',-15); cue(b(25)+0.25,'door-knock.mp3',-15,dur=0.4,fadeout=0.1)
cue(b(26),'candle-out.mp3',-22); cue(b(26)+0.2,'ghost-whispers.mp3',-26,skip=5,dur=2.4,fadeout=0.5)
cue(wt(27,5),'cup-saucer.mp3',-24); cue(e(27)-0.3,'heartbeat.mp3',-16); cue(e(27)+0.9,'heartbeat.mp3',-15)
cue(wt(28,6),'steps-wet-tiles.mp3',-22,dur=0.8,fadeout=0.2)
tj=wt(29,1); cue(tj,'js-sudden.mp3',-10); cue(tj,'tr-boom-deep.mp3',-11); cue(tj+0.02,'demon-screech.mp3',-17)   # the reversed feet
cue(b(30)+0.05,'msg-tone.mp3',-14); cue(b(30)+0.05,'phone-vibrate.mp3',-18,dur=1.3,fadeout=0.3); cue(b(31),'pops.mp3',-18)
cue(b(32)+0.2,'msg-tone.mp3',-15); cue(b(33)-0.1,'glitch.mp3',-20)
cue(b(34)+0.1,'door-knock.mp3',-13,dur=0.4,fadeout=0.1)          # the last knock, then nothing
cue(b(35),'tr-boom-dark.mp3',-16); cue(wt(35,1),'msg-tone.mp3',-13)
cue(b(36)+0.2,'camera-flash.mp3',-21)
jp=b(37); cue(jp,'js-evil-impact.mp3',-8); cue(jp,'tr-boom-deep.mp3',-9); cue(jp+0.02,'scream-distorted.mp3',-14); cue(jp+0.05,'monster-scream.mp3',-18)   # the photo: the main scare
cue(b(39),'swish-harsh.mp3',-20); cue(b(40)+0.3,'door-creak.mp3',-14,dur=3.0,fadeout=0.6); cue(b(40)+0.3,'heartbeat.mp3',-14); cue(b(40)+1.3,'heartbeat.mp3',-13)
cue(wt(41,2),'ding.mp3',-20); cue(b(42),'ding.mp3',-20)
cue(b(43),'ringtone.mp3',-15,dur=4.3,fadeout=0.2); cue(b(43)+4.3,'ringtone.mp3',-17,dur=2.5,fadeout=1.2); cue(b(43),'phone-vibrate.mp3',-19,dur=5.0,fadeout=0.5)
cue(e(43)+0.3,'tr-boom-deep.mp3',-13)
C.sort(key=lambda c:c['t'])
json.dump(dict(duration=D,fps=30,out='../renders/audio',voice='../assets/vo/vo_v2_padded.wav',cues=C),open('cues.json','w'),ensure_ascii=False,indent=0)
print(len(C),'cues')
