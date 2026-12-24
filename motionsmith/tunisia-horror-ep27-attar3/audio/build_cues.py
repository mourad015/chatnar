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

# «جلب الحبيب» الجزء الثالث
CALL=b(14)-0.25; MAN=b(15); NAME=wt(7,1); V=b(27); EN=e(33)+0.2
# the bed: silence is a sound too: it stops after the third "blash", when the light goes, and before the bill
cue(0.0,'es-miasma.mp3',g('hook',-20),skip=120,dur=b(3)-0.1,fadein=0.2,fadeout=0.4)
cue(b(3),'es-spiral.mp3',g('story',-16),skip=15,dur=b(7)-0.1-b(3),fadein=0.5,fadeout=0.15)
cue(b(9),'es-spiral.mp3',g('comedy',-18),skip=50,dur=e(11)+0.1-b(9),fadein=0.3,fadeout=0.06)
cue(MAN+0.6,'es-miasma.mp3',g('attar',-15),skip=60,dur=b(17)-0.1-(MAN+0.6),fadein=0.5,fadeout=0.3)
cue(b(17),'es-spiral.mp3',g('shops',-15),skip=30,dur=b(19)-0.05-b(17),fadein=0.3,fadeout=0.25)
cue(b(19)+0.3,'es-sleep-forever.mp3',g('bill',-19),skip=40,dur=b(25)-0.1-(b(19)+0.3),fadein=0.6,fadeout=0.2)
cue(b(25)+0.3,'es-miasma.mp3',g('tooth',-15),skip=30,dur=V-0.1-(b(25)+0.3),fadein=0.4,fadeout=0.4)
cue(V,'es-sleep-forever.mp3',g('vote',-19),skip=10,dur=D-V,fadein=1.0,fadeout=1.8)
transitions()
# room tone: his coals
cue(b(4),'campfire.mp3',-30,dur=b(9)-b(4),fadein=0.5,fadeout=0.5); cue(wt(13,2),'campfire.mp3',-28,dur=b(16)-wt(13,2),fadein=0.2,fadeout=0.5); cue(b(21),'campfire.mp3',-32,dur=b(25)-b(21),fadein=0.5,fadeout=0.3)
# hook
cue(0.0,'es-hit-scary.mp3',-15,dur=1.3,fadeout=0.6); cue(wt(0,5),'es-whisper-f.mp3',-19,dur=0.8,fadein=0.05,fadeout=0.3)
cue(wt(1,2),'fire-crackle.mp3',-24,dur=1.2,fadeout=0.4); cue(wt(2,3),'es-whisper-swell.mp3',-22,dur=1.3,fadeout=0.3)
# part two, solution two
cue(wt(3,6),'steps-stone.mp3',-24,dur=0.8,fadeout=0.3); cue(wt(3,11),'heartbeat-phone.wav',-19,dur=e(3)-wt(3,11)+0.2,fadeout=0.3)
cue(wt(4,4)-0.1,'pops.mp3',-20); cue(wt(4,5),'es-fire.mp3',-21,dur=1.6,fadein=0.05,fadeout=0.5)
for k_ in (8,10,11): cue(wt(4,k_),'es-lighter.mp3',-24,dur=0.5,fadeout=0.15)
# the name
cue(b(6),'paper-flip.mp3',-20); cue(wt(6,4),'pen-scribble.mp3',-27,dur=e(6)-wt(6,4),fadeout=0.2)
cue(NAME-0.75,'es-riser-strings.mp3',-25,skip=5.85,dur=0.75,fadeout=0.03); cue(NAME,'tr-boom-deep.mp3',-16); cue(NAME+0.35,'js-evil-impact.mp3',-19,dur=1.2,fadeout=0.7)
cue(b(8),'coins-drop.mp3',-23,dur=0.9,fadeout=0.3); cue(wt(8,3),'demon-growl.mp3',-25,dur=0.9,fadein=0.05,fadeout=0.4)
cue(wt(9,5),'skin-rub.mp3',-24,dur=0.5,fadeout=0.15)
# the brain: three flames
cue(b(10),'pops.mp3',-20)
for i,(li,kk) in enumerate(((11,0),(11,2),(11,5))): cue(wt(li,kk)+0.05,'es-lighter.mp3',-20+i,dur=0.6,fadeout=0.2); cue(wt(li,kk)+0.1,'ding.mp3',-26+2*i)
cue(b(12),'record-scratch.mp3',-22,dur=0.7,fadeout=0.2)
# the light goes, he comes
cue(wt(13,1),'light-off.mp3',-14); cue(wt(13,2),'wind-eerie.mp3',-24,dur=wt(13,4)-wt(13,2),fadein=0.2,fadeout=0.2); cue(wt(13,3),'es-fire.mp3',-19,dur=1.2,fadeout=0.4)
cue(CALL-0.35,'old-breath.mp3',-20,dur=0.6,fadeout=0.1)
cue(MAN,'es-hit-loud.mp3',-9,dur=0.9,fadeout=0.45); cue(MAN,'tr-boom-deep.mp3',-17); cue(wt(15,4),'ding.mp3',-24,dur=1.2,fadeout=0.5)
# the shops
cue(wt(16,3),'confetti.mp3',-25,dur=1.2,fadeout=0.4); cue(wt(16,6),'door-slide.mp3',-18,dur=1.4,fadeout=0.3)
for i in range(4): cue(wt(17,2*i+1),'es-knock-wood.mp3',-17); cue(wt(17,2*i),'tr-boom-dark.mp3',-24)
cue(b(18)+0.1,'braam-dark.mp3',-19,dur=2.0,fadeout=0.9); cue(wt(18,2),'bulb-buzz.mp3',-23,dur=1.0,fadeout=0.3)
# the ledger
cue(b(19)+0.05,'es-chest-creak.mp3',-20,dur=1.2,fadeout=0.3); cue(wt(20,3),'paper-flip.mp3',-22); cue(wt(20,4),'pen-scribble.mp3',-21,dur=wt(20,8)-wt(20,4),fadeout=0.1); cue(wt(20,8),'es-hit-scary.mp3',-19,dur=0.9,fadeout=0.5); cue(wt(20,8)+0.05,'pen-scribble.mp3',-17,dur=0.6,fadeout=0.2)
cue(wt(21,5),'es-gavel-x3.mp3',-20,dur=0.5,fadeout=0.2)
cue(b(22),'record-scratch.mp3',-24,dur=0.5,fadeout=0.2); cue(wt(22,5),'coins-drop.mp3',-24,dur=0.8,fadeout=0.3)
cue(wt(23,1),'ding.mp3',-23,dur=1.2,fadeout=0.5); cue(wt(24,1),'pops.mp3',-20); cue(wt(24,2),'coins-drop.mp3',-22,dur=1.0,fadeout=0.3)
# the tooth
cue(wt(25,2),'es-bone-crack.mp3',-15,dur=0.6,fadeout=0.2); cue(wt(25,2),'es-hit-scary.mp3',-12,dur=1.2,fadeout=0.6); cue(wt(25,3),'heartbeat-phone.wav',-16,dur=b(26)-wt(25,3)+0.5,fadeout=0.3)
cue(wt(26,2)-0.05,'pops.mp3',-18); cue(wt(26,3),'ding.mp3',-21)
# the choice
for i in (28,29,30): cue(b(i)-0.3,'ding.mp3',-24)
cue(wt(28,3)-0.25,'coins-drop.mp3',-20,dur=0.9,fadeout=0.3); cue(wt(28,6),'pour-bowl.mp3',-25,dur=1.2,fadein=0.05,fadeout=0.4)
cue(b(29)+0.5,'skin-rub.mp3',-23,dur=1.0,fadeout=0.3); cue(wt(29,7),'souk-amb.mp3',-25,dur=e(29)-wt(29,7),fadein=0.1,fadeout=0.3); cue(wt(30,1),'ding.mp3',-26,dur=1.0,fadeout=0.4)
cue(b(31),'record-scratch.mp3',-20,dur=0.7,fadeout=0.2); cue(wt(31,1),'pen-scribble.mp3',-18,dur=0.7,fadeout=0.2)
cue(b(33)+0.1,'typing.mp3',-22,dur=1.0,fadeout=0.1); cue(wt(33,3),'es-whisper-f.mp3',-18,dur=1.0,fadein=0.05,fadeout=0.3)
cue(EN+0.25,'es-lighter.mp3',-18,dur=0.6,fadeout=0.2); cue(EN+0.35,'es-hit-scary.mp3',-15,dur=1.6,fadeout=0.8)
finish([MAN,NAME,wt(25,2)])
