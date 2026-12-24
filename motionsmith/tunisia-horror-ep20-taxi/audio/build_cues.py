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
        if tr.startswith("whip"): cue(t-0.2,"swish-bright.mp3",-26)
        elif tr=="zoom": cue(t-0.25,"swish-harsh.mp3",-27)
        elif tr=="flash": cue(t-0.05,"camera-flash.mp3",-26)
        elif tr in("cloth","fog"): cue(t-0.35,"whoosh-reverse.mp3",-27)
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

# Reel 6 «التاكسي بلاش»
FL=wt(0,7)+0.1; J0=b(13); J1=wt(17,3); J2=wt(19,1); J3=wt(20,4)
cue(0.0,'es-miasma.mp3',g('hook',-20),skip=120,dur=b(3)-0.1,fadein=0.3,fadeout=0.4)
cue(b(3),'es-i-cant-see.mp3',g('station',-6),skip=0,dur=b(6)-b(3),fadein=0.8,fadeout=0.5)
cue(b(6),'es-spiral.mp3',g('brain',-15),skip=15,dur=b(9)-b(6),fadein=0.5,fadeout=0.6)
cue(b(9),'es-miasma.mp3',g('taxi',-15),skip=30,dur=J1-0.3-b(9),fadein=0.8,fadeout=0.12)
cue(b(9),'drone-deep.mp3',-28,skip=20,dur=J1-0.3-b(9),fadein=1.5,fadeout=0.12)
cue(J1+1.2,'es-miasma.mp3',g('girl',-9),skip=112,dur=b(22)-(J1+1.2),fadein=0.8,fadeout=0.6)
cue(b(22),'es-sleep-forever.mp3',g('vote',-19),skip=10,dur=D-b(22),fadein=1.5,fadeout=1.8)
transitions()
# ambience: rain at the station, rain on the roof and the old engine inside
cue(0.0,'es-rain-car.mp3',-32,dur=b(9),fadein=0.5,fadeout=0.5); cue(b(9),'es-rain-car.mp3',-26,skip=4,dur=b(22)-b(9),fadein=0.5,fadeout=0.8); cue(b(9),'es-engine-idle.mp3',-26,dur=min(18,b(22)-b(9)),fadein=0.8,fadeout=1.0); cue(b(9)+17.5,'es-engine-idle.mp3',-26,dur=max(1,b(22)-b(9)-17.5),fadein=0.5,fadeout=1.0)
# hook
cue(0.0,'es-hit-scary.mp3',-16,dur=1.4,fadeout=0.6); cue(0.8,'brake-stop.mp3',-30,skip=1.5,dur=1.2,fadein=0.1,fadeout=0.4)
cue(FL-0.02,'es-hit-loud.mp3',-10,dur=0.6,fadeout=0.3); cue(FL,'es-whisper-f.mp3',-20,dur=0.6,fadeout=0.2); cue(FL,'tr-boom-deep.mp3',-18)
# station
cue(b(3),'clock-tick.mp3',2,dur=2.0,fadeout=0.3); cue(b(3),'wind-eerie.mp3',-28,dur=b(5)-b(3),fadein=0.5,fadeout=0.5); cue(b(4)+0.4,'brake-stop.mp3',-28,skip=1.5,dur=1.3,fadein=0.1,fadeout=0.4); cue(wt(5,6),'pops.mp3',-20)
cue(b(8),'record-scratch.mp3',-19,dur=1.0,fadeout=0.2); cue(wt(8,5),'coins-drop.mp3',-7,dur=1.0,fadeout=0.3); cue(wt(8,11),'glitch.mp3',-16)
# inside
cue(b(9),'es-car-door.mp3',-14); cue(b(10),'drips.mp3',-2,dur=e(10)-b(10),fadeout=0.3); cue(b(11),'radio-tune.mp3',-20,dur=4.3,fadein=0.1,fadeout=0.3); cue(39.88,'radio-tune.mp3',-13,skip=0.88,dur=wt(12,1)+0.02-39.88,fadein=0.2,fadeout=0.03); cue(wt(12,1)-0.1,'light-off.mp3',-5,skip=5.15,dur=0.4,fadein=0.03,fadeout=0.15)
cue(J0,'es-hit-scary.mp3',-5,dur=1.0,fadeout=0.4); cue(J0,'heartbeat-phone.wav',-14,dur=e(15)-J0,fadein=0.2,fadeout=0.3)
cue(wt(16,3),'es-whisper-swell.mp3',-9,dur=1.2,fadeout=0.3)
cue(J1,'es-hit-loud.mp3',-6,dur=0.8,fadeout=0.4); cue(J1+0.02,'js-evil-impact.mp3',-15); cue(J1,'drips.mp3',4,dur=e(17)-J1,fadeout=0.4)
cue(wt(18,3),'wind-eerie.mp3',-24,dur=1.6,fadein=0.2,fadeout=0.4); cue(68.36,'es-whisper-f.mp3',-6,dur=0.55,fadein=0.05,fadeout=0.25)
cue(J2,'es-hit-scary.mp3',-5,dur=1.0,fadeout=0.4); cue(J2,'drips.mp3',4,dur=1.4,fadeout=0.4)
cue(J3,'tr-boom-deep.mp3',-15); cue(J3,'es-hit-scary.mp3',-5,dur=1.0,fadeout=0.4)
cue(b(21),'wind-eerie.mp3',-13,dur=e(21)-b(21)+1,fadein=0.3,fadeout=0.5); cue(wt(21,4),'splash.mp3',-7,dur=1.2,fadeout=0.4)
# choice
cue(wt(23,0)-0.3,'ding.mp3',-24); cue(b(24)-0.3,'ding.mp3',-24); cue(b(25)-0.35,'ding.mp3',-24)
cue(wt(23,2),'es-car-door.mp3',-18); cue(92.02,'es-whisper-f.mp3',-6,dur=0.45,fadein=0.05,fadeout=0.2); cue(wt(25,6),'pops.mp3',-19)
cue(e(27)+0.3,'es-splash-big.mp3',-16,dur=1.8,fadeout=0.8)
finish([FL,J0,J1,J2,J3])
