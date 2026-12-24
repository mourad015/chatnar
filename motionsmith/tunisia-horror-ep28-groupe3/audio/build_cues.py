import json, sys, os
from level_music import level, chain
BJ=json.load(open("../plan/beats.json")); B=BJ["phrases"]; SH=json.load(open("../plan/shots.json"))
b=lambda i:B[i]["start"]; e=lambda i:B[i]["end"]; wt=lambda i,k:B[i]["words"][min(k,len(B[i]["words"])-1)]["t"]
D=float(open("../src/data.js").read().split("DURATION = ")[1].split(";")[0]); C=[]
MUS=("es-i-cant","es-miasma","es-sleep","es-spiral")
def cue(t,f,g,**k):
    d=dict(t=round(max(0,t),3),file=("../assets/music/" if f.startswith(MUS) else "../assets/sfx/")+f,gain=g,align="start"); d.update(k); C.append(d)
G=json.load(open("music_gains.json")) if os.path.exists("music_gains.json") else {}
g=lambda k,v:G.get(k,v)
def transitions():
    for s in SH[1:]:
        t,tr=s["t"],s["tr"]
        if tr.startswith("whip"): cue(t-0.42,"swish-bright.mp3",-27)
        elif tr=="zoom": cue(t-0.25,"swish-harsh.mp3",-27)
        elif tr=="flash": cue(t-0.05,"camera-flash.mp3",-26)
        elif tr in("cloth","fog","smoke","petals"): cue(t-0.45,"whoosh-reverse.mp3",-27)
        elif tr=="dip": cue(t-0.1,"dark-thud.mp3",-25)
        elif tr=="slam": cue(t-0.03,"tr-boom-dark.mp3",-20)
def finish(SC):
    global C
    EXTRA=float(os.environ.get("EXTRA","9"))
    for c in C:
        if "/music/" not in c["file"] and any(j-0.1<=c["t"]<=j+0.3 for j in SC): c["gain"]-=EXTRA
    if len(sys.argv)>1: C=[c for c in C if "/music/" in c["file"] or "drone" in c["file"]]
    C=chain(C)
    C=[level(c) if "/music/" in c["file"] else c for c in C] # steady bed
    C.sort(key=lambda c:c["t"])
    d=dict(duration=D,fps=30,out="../renders/audio" if len(sys.argv)<2 else "../cache/mus",cues=C)
    if len(sys.argv)<2: d["voice"]="../assets/vo/vo_mix.wav"
    json.dump(d,open("cues.json" if len(sys.argv)<2 else "_mus.json","w"),ensure_ascii=False,indent=0)
    print(len(C),"cues")

# «قروب العايلة» الجزء الثالث
TURN=wt(0,10); LOCK=wt(21,4); BURST=wt(20,4); BEH=wt(18,2); MUM=b(27); DRIP=wt(29,4); V=b(30); EN=e(35)+0.2
# the bed: warm only when the roses win; silence before the mother is named
cue(0.0,'es-miasma.mp3',g('hook',-20),skip=60,dur=b(3)-0.1,fadein=0.2,fadeout=0.4)
cue(b(3),'es-spiral.mp3',g('story',-16),skip=15,dur=b(7)-0.05-b(3),fadein=0.5,fadeout=0.2)
cue(b(8),'es-spiral.mp3',g('comedy',-18),skip=50,dur=b(10)-0.1-b(8),fadein=0.3,fadeout=0.1)
cue(b(10)+0.2,'es-miasma.mp3',g('behind',-15),skip=120,dur=b(14)-0.1-(b(10)+0.2),fadein=0.4,fadeout=0.4)
cue(b(14),'es-sleep-forever.mp3',g('roses',-19),skip=40,dur=b(18)-0.05-b(14),fadein=0.6,fadeout=0.1)
cue(b(18)+0.1,'es-spiral.mp3',g('burn',-15),skip=30,dur=b(22)-0.1-(b(18)+0.1),fadein=0.3,fadeout=0.5)
cue(b(22),'es-sleep-forever.mp3',g('home',-19),skip=10,dur=b(26)-0.1-b(22),fadein=0.8,fadeout=0.4)
cue(MUM+0.6,'es-miasma.mp3',g('mother',-15),skip=30,dur=V-0.1-(MUM+0.6),fadein=0.5,fadeout=0.4)
cue(V,'es-sleep-forever.mp3',g('vote',-19),skip=70,dur=D-V,fadein=1.0,fadeout=1.8)
transitions()
# hook
cue(0.0,'es-hit-scary.mp3',-15,dur=1.3,fadeout=0.6); cue(0.1,'wind-eerie.mp3',-25,dur=e(0),fadein=0.3,fadeout=0.4); cue(wt(0,6),'heartbeat-phone.wav',-19,dur=TURN-wt(0,6),fadeout=0.1)
cue(TURN,'es-bone-crack.mp3',-16,dur=0.6,fadeout=0.2); cue(wt(1,2),'cup-saucer.mp3',-22,dur=0.7,fadeout=0.2); cue(wt(2,2),'pot-boil.mp3',-24,dur=1.6,fadein=0.1,fadeout=0.4)
# part two, solution one
cue(wt(3,5),'es-fist-knocks.mp3',-16,dur=1.0,fadeout=0.2); cue(wt(3,8),'es-creak-long.mp3',-21,dur=1.3,fadeout=0.3); cue(wt(3,12),'es-old-ringtone.mp3',-25,dur=1.0,fadeout=0.3)
cue(wt(4,4)-0.12,'es-knock-wood.mp3',-15); cue(wt(4,5),'es-key-turn.mp3',-18,dur=0.8,fadeout=0.2)
cue(b(5),'barefoot-run.mp3',-18,dur=wt(5,1)-b(5),fadeout=0.1); cue(wt(5,1),'door-creak.mp3',-16,dur=1.2,fadeout=0.3)
cue(b(6),'tr-boom-deep.mp3',-18); cue(b(7),'panic-breath.mp3',-22,dur=1.2,fadeout=0.2); cue(wt(7,4),'scream.mp3',-24,dur=0.8,fadeout=0.35)
# the brain wants the bowl
cue(wt(8,1)-0.1,'pops.mp3',-20); cue(b(9),'record-scratch.mp3',-23,dur=0.6,fadeout=0.2); cue(wt(9,3),'ding.mp3',-23); cue(wt(9,4),'swish-bright.mp3',-25,dur=0.6,fadeout=0.2); cue(wt(9,7),'bowls-fall.mp3',-27,dur=0.5,fadeout=0.2)
# behind you
cue(b(10)-0.1,'es-creak-long.mp3',-17,dur=1.8,fadein=0.05,fadeout=0.3); cue(wt(10,3),'drips.mp3',-19,dur=1.0,fadeout=0.3)
cue(b(11),'es-whisper-f.mp3',-22,dur=0.9,fadein=0.05,fadeout=0.3); cue(wt(11,4),'msg-tone.mp3',-24); cue(b(13),'es-hit-loud.mp3',-11,dur=0.9,fadeout=0.45)
# the morning, the shield
cue(b(14),'cup-saucer.mp3',-23,dur=0.8,fadeout=0.2); cue(wt(14,4),'msg-tone.mp3',-21); cue(wt(14,6),'confetti.mp3',-26,dur=1.0,fadeout=0.4); cue(wt(15,1),'record-scratch.mp3',-25,dur=0.5,fadeout=0.2)
cue(wt(16,3),'es-whisper-swell.mp3',-22,dur=1.2,fadeout=0.4); cue(wt(16,4),'ding.mp3',-22); cue(wt(17,2),'key-lock.mp3',-14); cue(wt(17,5),'demon-growl.mp3',-22,dur=1.1,fadein=0.05,fadeout=0.4); cue(wt(17,5),'window-hits.mp3',-22,dur=0.9,fadeout=0.3)
# the steps, the roses
cue(b(18),'steps-wet-tiles.mp3',-13,dur=BEH-b(18),fadeout=0.05); cue(BEH,'es-hit-scary.mp3',-11,dur=1.1,fadeout=0.5); cue(BEH+0.1,'ghost-breath.mp3',-18,dur=0.9,fadeout=0.3)
cue(wt(19,1),'es-key-turn.mp3',-20,dur=0.5,fadeout=0.2)
n=8
for i in range(n): cue(b(20)+(BURST-b(20))*(i/n)**0.7,'msg-tone.mp3' if i%2==0 else 'pops.mp3',-24+i*0.6)
cue(BURST-0.6,'es-riser-strings.mp3',-25,skip=6.0,dur=0.6,fadeout=0.03); cue(BURST,'js-powerful.mp3',-15,dur=1.8,fadeout=0.9); cue(BURST+0.05,'confetti.mp3',-22,dur=1.2,fadeout=0.4)
cue(b(21),'es-fire.mp3',-17,dur=wt(21,3)-b(21),fadeout=0.3); cue(b(21)+0.3,'demon-screech.mp3',-25,dur=1.1,fadein=0.05,fadeout=0.4); cue(LOCK,'door-slam.mp3',-11,dur=0.9,fadeout=0.4)
# her face
cue(wt(22,1),'skin-rub.mp3',-26,dur=1.0,fadein=0.1,fadeout=0.4); cue(wt(23,3),'ding.mp3',-22); cue(b(24),'cup-saucer.mp3',-23,dur=0.7,fadeout=0.2); cue(wt(25,3),'tinnitus.mp3',-30,dur=e(25)-wt(25,3)+0.2,fadein=0.2,fadeout=0.3)
for i in range(5): cue(b(26)+(wt(26,4)-b(26))*i/5,'pops.mp3',-23)
cue(wt(26,4),'heartbeat-phone.wav',-16,dur=MUM-wt(26,4)-0.05,fadeout=0.05)
cue(MUM,'es-hit-scary.mp3',-9,dur=1.3,fadeout=0.6); cue(MUM,'tr-boom-deep.mp3',-16); cue(MUM+0.5,'drips.mp3',-18,dur=1.0,fadeout=0.3)
cue(b(28),'es-rain-car.mp3',-26,dur=wt(28,3)-b(28),fadein=0.1,fadeout=0.3); cue(wt(28,3),'drips.mp3',-20,dur=1.2,fadeout=0.3)
cue(b(29),'tap-water.mp3',-23,dur=wt(29,3)-b(29),fadein=0.1,fadeout=0.2); cue(wt(29,3),'drips.mp3',-15,dur=0.8,fadeout=0.2); cue(DRIP,'es-hit-loud.mp3',-11,dur=0.9,fadeout=0.45)
# the choice
for i in (31,32,33): cue(b(i)-0.3,'ding.mp3',-24)
cue(wt(31,2),'door-slam.mp3',-16,dur=0.8,fadeout=0.3); cue(wt(31,6),'door-creak.mp3',-21,dur=0.7,fadeout=0.2); cue(wt(31,8),'record-scratch.mp3',-22,dur=0.6,fadeout=0.2); cue(wt(31,9),'girls-laugh.mp3',-27,dur=1.4,fadein=0.05,fadeout=0.4)
cue(wt(32,2),'msg-tone.mp3',-20); cue(wt(32,4),'drips.mp3',-17,dur=0.9,fadeout=0.3); cue(wt(32,5),'es-vibrate.mp3',-22,dur=0.6,fadeout=0.2)
cue(wt(33,3),'pops.mp3',-20); cue(wt(33,4),'cicadas.mp3',-26,dur=e(33)-wt(33,4),fadein=0.2,fadeout=0.3); cue(wt(33,12),'msg-tone.mp3',-18)
cue(b(35)+0.1,'typing.mp3',-24,dur=0.8,fadeout=0.1); cue(wt(35,4),'msg-tone.mp3',-19); cue(wt(35,6),'ding.mp3',-20)
cue(EN+0.3,'es-fist-single.mp3',-13); cue(EN+0.35,'es-hit-scary.mp3',-15,dur=1.6,fadeout=0.8)
finish([BEH,MUM,DRIP,b(13)])
