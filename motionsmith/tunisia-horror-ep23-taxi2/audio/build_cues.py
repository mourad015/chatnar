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

# «التاكسي بلاش» الجزء الثاني
J1=wt(0,4)+0.36; SAF=wt(9,4); BR=wt(10,2); NM=wt(16,1); YOU=wt(22,1); V=b(26); EN=e(31)+0.2
cue(0.0,'es-miasma.mp3',g('hook',-20),skip=120,dur=b(3)-0.1,fadein=0.3,fadeout=0.4)
cue(b(3),'es-spiral.mp3',g('story',-15),skip=15,dur=b(8)-0.1-b(3),fadein=0.5,fadeout=0.3)
cue(b(8),'es-i-cant-see.mp3',g('song',-3),skip=0,dur=SAF-0.12-b(8),fadein=0.8,fadeout=0.12)
cue(SAF+0.7,'es-miasma.mp3',g('bridge',-14),skip=60,dur=b(15)-0.05-(SAF+0.7),fadein=0.6,fadeout=0.4)
cue(b(15),'es-spiral.mp3',g('name',-16),skip=40,dur=NM-0.12-b(15),fadein=0.4,fadeout=0.1)
cue(NM+0.9,'es-sleep-forever.mp3',g('home',-20),skip=40,dur=b(21)-0.35-(NM+0.9),fadein=0.8,fadeout=0.5)
cue(b(21),'es-miasma.mp3',g('wheel',-14),skip=30,dur=V-0.1-b(21),fadein=0.5,fadeout=0.4)
cue(V,'es-sleep-forever.mp3',g('vote',-19),skip=10,dur=D-V,fadein=1.2,fadeout=1.8)
transitions()
# rain on the roof, the old engine
cue(0.0,'es-rain-car.mp3',-30,dur=b(20),fadein=0.5,fadeout=1.0); cue(b(21),'es-rain-car.mp3',-30,skip=4,dur=V-b(21),fadein=0.6,fadeout=0.8)
cue(b(3)+0.3,'es-engine-idle.mp3',-30,dur=b(7)-b(3)-0.3,fadein=0.6,fadeout=0.6); cue(b(8),'es-engine-idle.mp3',-30,dur=BR-b(8),fadein=0.6,fadeout=0.1)
# hook
cue(0.0,'es-hit-scary.mp3',-16,dur=1.4,fadeout=0.6); cue(wt(0,3),'es-whisper-f.mp3',-18,dur=0.6,fadein=0.05,fadeout=0.2)
cue(J1-0.02,'es-hit-loud.mp3',-10,dur=0.7,fadeout=0.35); cue(J1,'tr-boom-deep.mp3',-18)
cue(b(1),'drips.mp3',-18,dur=e(1)-b(1),fadeout=0.3); cue(wt(1,3),'ding.mp3',-22); cue(wt(2,3),'drips.mp3',-16,dur=1.0,fadeout=0.3)
# part one, solution two, the brain
cue(wt(3,4)-0.1,'es-car-door.mp3',-18); cue(wt(4,4)-0.15,'pops.mp3',-19); cue(wt(4,5),'es-whisper-swell.mp3',-22,dur=1.0,fadeout=0.3)
cue(wt(5,4),'es-ringback.mp3',-24,dur=1.3,fadeout=0.2); cue(wt(6,1)-0.1,'pops.mp3',-19)
cue(b(7),'typing.mp3',-24,dur=wt(7,2)-b(7),fadeout=0.05); cue(wt(7,2),'record-scratch.mp3',-20,dur=0.8,fadeout=0.2)
# the song, the bridge, the brake
cue(wt(8,2),'ghost-whispers.mp3',-24,dur=e(8)-wt(8,2),fadein=0.3,fadeout=0.4); cue(b(9),'wind-eerie.mp3',-24,dur=SAF-b(9),fadein=0.3,fadeout=0.05)
cue(SAF,'es-hit-scary.mp3',-9,dur=1.2,fadeout=0.6); cue(SAF,'tr-boom-deep.mp3',-17)
cue(BR,'brake-stop.mp3',-14,skip=0.6,dur=wt(10,5)-BR+0.3,fadein=0.03,fadeout=0.4); cue(BR,'splash.mp3',-20,dur=0.8,fadeout=0.3)
# the family
cue(wt(11,2)-0.2,'es-car-door.mp3',-17); cue(wt(12,1),'record-scratch.mp3',-23,dur=0.6,fadeout=0.2); cue(b(13),'drips.mp3',-20,dur=1.2,fadeout=0.3)
cue(wt(13,3)+0.5,'es-splash-big.mp3',-18,dur=1.7,fadeout=0.7)
cue(b(15),'drips.mp3',-18,dur=e(15)-b(15),fadeout=0.4); cue(b(16)-0.3,'es-whisper-swell.mp3',-19,dur=NM-b(16)+0.25,fadeout=0.05)
cue(NM+0.28,'es-hit-loud.mp3',-7,dur=0.9,fadeout=0.45); cue(NM+0.30,'js-evil-impact.mp3',-16,dur=1.6,fadeout=0.8)
cue(wt(17,8),'ding.mp3',-24); cue(b(20),'steps-stone.mp3',-21,dur=e(20)-b(20),fadein=0.2,fadeout=0.6); cue(wt(20,2),'es-bells-small.mp3',-25,skip=1.6,dur=1.4,fadeout=0.6)
# the taxi wants a driver
cue(b(21)-0.2,'es-creak-long.mp3',-20,dur=1.8,fadein=0.1,fadeout=0.3); cue(wt(21,5),'key-lock.mp3',-14)
cue(YOU-0.7,'es-riser-strings.mp3',-24,skip=5.9,dur=0.7,fadeout=0.03); cue(YOU,'es-hit-scary.mp3',-8,dur=1.2,fadeout=0.6); cue(YOU+0.02,'tr-boom-deep.mp3',-16); cue(YOU+0.3,'heartbeat-phone.wav',-15,dur=b(23)-YOU-0.3,fadeout=0.3)
cue(b(23)+0.1,'skin-rub.mp3',-20,dur=1.2,fadeout=0.3); cue(wt(23,5)-0.1,'drips.mp3',-15,dur=0.9,fadeout=0.2)
cue(b(24),'clock-tick.mp3',-24,dur=wt(24,4)-b(24),fadeout=0.3); cue(wt(24,6),'heartbeat-phone.wav',-15,dur=e(24)-wt(24,6)+0.2,fadeout=0.3)
cue(b(25),'door-slide.mp3',-20,dur=0.9,fadeout=0.2); cue(wt(25,5),'tr-boom-deep.mp3',-19); cue(wt(25,6)+0.35,'js-evil-impact.mp3',-19,dur=0.9,fadeout=0.6)
# the choice
cue(b(28)-0.3,'ding.mp3',-24); cue(b(29)-0.3,'ding.mp3',-24); cue(b(27)-0.2,'ding.mp3',-24)
cue(wt(27,2),'barefoot-run.mp3',-19,dur=0.9,fadeout=0.3); cue(wt(27,3),'wind-eerie.mp3',-26,dur=e(27)-wt(27,3)+0.3,fadein=0.2,fadeout=0.4); cue(b(28)+0.3,'es-car-door.mp3',-20)
cue(wt(29,4),'pour-bowl.mp3',-24,dur=1.4,fadein=0.1,fadeout=0.4); cue(wt(29,7),'pops.mp3',-19)
cue(b(31)+0.1,'paper-flip.mp3',-23); cue(wt(31,3)-0.1,'es-key-turn.mp3',-22,dur=0.6,fadeout=0.2); cue(wt(31,5),'pops.mp3',-19)
cue(EN+0.3,'es-car-door.mp3',-15); cue(EN+0.35,'es-hit-scary.mp3',-15,dur=1.6,fadeout=0.8)
finish([J1,SAF,NM+0.28,YOU])
