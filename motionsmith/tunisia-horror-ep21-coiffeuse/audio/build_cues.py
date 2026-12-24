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
        if tr.startswith("whip"): cue(t-0.2,"swish-bright.mp3",-14)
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

# Reel 7 «الكوافيرة بلاش»
FL=wt(0,5)+0.1; J0=wt(16,6); J1=wt(17,6); J2=b(20)
cue(0.0,'es-miasma.mp3',g('hook',-20),skip=120,dur=b(3)-0.1,fadein=0.3,fadeout=0.4)
cue(b(3),'es-spiral.mp3',g('story',-15),skip=15,dur=b(8)-b(3),fadein=0.5,fadeout=0.8)
cue(b(8),'es-i-cant-see.mp3',g('salon',-1),skip=0,dur=J0-0.3-b(8),fadein=1.0,fadeout=0.12)
cue(J0+0.8,'es-miasma.mp3',g('shelf',-15),skip=30,dur=wt(17,5)+0.35-(J0+0.8),fadein=0.5,fadeout=0.15)
cue(b(18),'es-sleep-forever.mp3',g('morning',-23),skip=40,dur=J2-0.3-b(18),fadein=1.0,fadeout=0.12)
cue(J2+1.2,'es-miasma.mp3',g('attar',-14),skip=60,dur=b(23)-(J2+1.2),fadein=0.6,fadeout=0.5)
cue(b(23),'es-sleep-forever.mp3',g('vote',-19),skip=10,dur=D-b(23),fadein=1.5,fadeout=1.8)
transitions()
# hook
cue(0.0,'es-hit-scary.mp3',-16,dur=1.4,fadeout=0.6); cue(0.0,'es-hairdryer.mp3',-30,dur=FL,fadein=0.3,fadeout=0.1); cue(wt(0,3),'es-scissors.mp3',-16,dur=1.2,fadeout=0.3)
cue(FL-0.02,'es-hit-loud.mp3',-10,dur=0.6,fadeout=0.3); cue(FL,'es-whisper-f.mp3',-20,dur=0.6,fadeout=0.2); cue(FL,'tr-boom-deep.mp3',-18)
# story, brain
cue(b(3),'cafe-walla.mp3',-30,dur=e(3)-b(3),fadein=0.3,fadeout=0.3); cue(b(4),'msg-tone.mp3',-18); cue(wt(4,8),'pops.mp3',-19)
cue(b(7),'record-scratch.mp3',-19,dur=1.0,fadeout=0.2); cue(wt(7,5),'coins-drop.mp3',-16,dur=1.0,fadeout=0.3); cue(wt(7,9)+0.3,'goat.mp3',-20,dur=1.2,fadeout=0.4)
# salon
cue(b(8),'steps-stone.mp3',-22,dur=1.4,fadeout=0.3); cue(wt(8,3),'es-whisper-swell.mp3',-17,dur=1.2,fadeout=0.3)
cue(b(9),'es-hairdryer.mp3',-28,dur=e(11)-b(9),fadein=0.4,fadeout=0.5)
cue(b(12),'es-scissors.mp3',-15,dur=3.0,fadeout=0.4); cue(wt(12,5),'paper-flip.mp3',-20)
cue(b(15),'skin-rub.mp3',-22,dur=1.0,fadeout=0.3); cue(wt(15,4),'pen-scribble.mp3',-5,dur=e(15)-wt(15,4)+0.2,fadeout=0.2)
cue(J0-0.2,'es-hit-scary.mp3',-9,dur=1.4,fadeout=0.5); cue(J0,'es-whisper-swell.mp3',-24,dur=1.2,fadeout=0.3)
cue(J1,'es-hit-loud.mp3',-6,dur=0.8,fadeout=0.4); cue(J1+0.02,'js-evil-impact.mp3',-15)
# souk, attar, smoke
cue(b(18),'es-crowd-walla.mp3',-30,dur=b(20)-b(18),fadein=0.4,fadeout=0.3); cue(wt(19,5),'newspaper.mp3',-9,dur=0.8,fadeout=0.3)
cue(J2,'es-hit-loud.mp3',-6,dur=0.8,fadeout=0.4); cue(J2,'tr-boom-deep.mp3',-16); cue(b(21),'es-whisper-swell.mp3',-14,dur=1.4,fadeout=0.4)
cue(b(22),'es-fire.mp3',-18,dur=e(22)-b(22),fadein=0.3,fadeout=0.5); cue(wt(22,6),'wind-eerie.mp3',-24,dur=e(22)-wt(22,6)+0.6,fadein=0.3,fadeout=0.4)
# choice
cue(wt(24,0)-0.3,'ding.mp3',-24); cue(b(25)-0.3,'ding.mp3',-24); cue(b(26)-0.35,'ding.mp3',-24)
cue(wt(24,3),'steps-stone.mp3',-13,dur=1.0,fadeout=0.3); cue(wt(25,2),'es-scissors.mp3',-18,dur=1.2,fadeout=0.3); cue(wt(25,5),'es-lighter.mp3',-14); cue(wt(26,5),'pops.mp3',-19)
cue(e(28)+0.3,'es-hit-scary.mp3',-14,dur=1.6,fadeout=0.8)
finish([FL,J0,J1,J2])
