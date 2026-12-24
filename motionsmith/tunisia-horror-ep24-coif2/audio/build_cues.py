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

# «الكوافيرة بلاش», part 2
FL=wt(0,5)+0.1; J1=wt(11,1); J2=wt(16,1); J3=wt(21,2); J4=wt(23,2); J5=wt(24,4)-0.05; J6=wt(26,5)
cue(0.0,'es-miasma.mp3',g('hook',-20),skip=120,dur=b(3)-0.1,fadein=0.3,fadeout=0.4)
cue(b(3),'es-spiral.mp3',g('story',-15),skip=15,dur=b(5)-b(3),fadein=0.5,fadeout=0.8)
cue(b(5),'es-i-cant-see.mp3',g('salon',-1),skip=0,dur=b(11)-0.25-b(5),fadein=1.0,fadeout=0.15)
cue(J1+0.7,'es-miasma.mp3',g('habiba',-15),skip=30,dur=e(15)+0.05-(J1+0.7),fadein=0.6,fadeout=0.12)
cue(b(18),'es-spiral.mp3',g('brain',-15),skip=40,dur=b(20)-0.2-b(18),fadein=0.4,fadeout=0.3)
cue(b(20),'es-i-cant-see.mp3',g('wig',-4),skip=30,dur=J3-0.3-b(20),fadein=0.6,fadeout=0.12)
cue(b(22),'es-miasma.mp3',g('mirror',-14),skip=60,dur=J6-0.3-b(22),fadein=0.8,fadeout=0.12)
cue(b(27),'es-sleep-forever.mp3',g('vote',-19),skip=10,dur=D-b(27),fadein=1.2,fadeout=1.8)
transitions()
# hook: the lock crawls and whispers
cue(0.0,'es-hit-scary.mp3',-16,dur=1.4,fadeout=0.6); cue(0.0,'skin-rub.mp3',-26,dur=FL,fadein=0.1,fadeout=0.1); cue(wt(0,3),'ghost-whispers.mp3',-22,dur=max(0.4,FL-wt(0,3)-0.05),fadein=0.1,fadeout=0.05)
cue(FL-0.02,'es-hit-loud.mp3',-10,dur=0.6,fadeout=0.3); cue(FL,'es-whisper-f.mp3',-20,dur=0.6,fadeout=0.2); cue(FL,'tr-boom-deep.mp3',-18)
cue(b(1),'snake-hiss.mp3',-28,dur=1.2,fadein=0.2,fadeout=0.4); cue(wt(2,3),'es-whisper-swell.mp3',-19,dur=1.2,fadeout=0.3)
# last time
cue(wt(3,7),'es-hairdryer.mp3',-30,dur=1.3,fadein=0.2,fadeout=0.3); cue(wt(3,9),'es-scissors.mp3',-8,dur=1.0,fadeout=0.2); cue(wt(3,11),'paper-flip.mp3',-20)
# back to the salon at midnight
cue(b(4),'steps-stone.mp3',-12,dur=wt(4,5)-b(4),fadeout=0.3); cue(wt(4,2)-0.05,'ding.mp3',-24); cue(wt(4,7),'skin-rub.mp3',-24,dur=0.9,fadeout=0.3)
cue(b(5)+0.1,'es-creak-long.mp3',-16,dur=1.6,fadein=0.1,fadeout=0.4); cue(wt(5,2),'tube-hum.mp3',-30,dur=b(11)-wt(5,2),fadein=0.3,fadeout=0.4)
cue(wt(6,6)-0.1,'ghost-whispers.mp3',-15,dur=b(8)-wt(6,6),fadein=0.3,fadeout=0.6)
cue(wt(8,2),'paper-flip.mp3',-18); cue(wt(8,3),'tr-boom-dark.mp3',-21); cue(wt(9,5)-0.1,'es-whisper-swell.mp3',-17,dur=1.6,fadeout=0.4)
cue(wt(9,7),'es-bells-small.mp3',-26,skip=1.6,dur=1.3,fadein=0.1,fadeout=0.5); cue(b(10),'ghost-whispers.mp3',-21,skip=6,dur=e(10)-b(10),fadein=0.2,fadeout=0.4)
# Habiba
cue(b(11),'steps-stone.mp3',-6,dur=J1-b(11),fadeout=0.05); cue(J1,'es-hit-scary.mp3',-8,dur=1.2,fadeout=0.5); cue(J1,'dark-thud.mp3',-18)
cue(b(12),'heartbeat-phone.wav',-15,dur=min(2.4,e(12)-b(12)),fadein=0.2,fadeout=0.3); cue(b(13),'join-chime.mp3',-26,dur=1.4,fadeout=0.6)
cue(wt(15,1)-0.1,'es-creak-long.mp3',-20,skip=1.5,dur=max(0.4,e(15)-wt(15,1)+0.1),fadein=0.05,fadeout=0.1) # then silence: only your eyes
cue(J2,'es-hit-loud.mp3',-6,dur=0.8,fadeout=0.4); cue(J2+0.02,'js-evil-impact.mp3',-15,dur=2.0,fadeout=0.8)
cue(wt(17,2),'barefoot-run.mp3',-14,dur=e(17)+0.2-wt(17,2),fadeout=0.3)
# the Tunisian brain
cue(wt(18,1)-0.1,'pops.mp3',-19); cue(b(19),'record-scratch.mp3',-19,dur=0.9,fadeout=0.2); cue(wt(19,2),'paper-flip.mp3',-20); cue(wt(19,3),'paper-flip.mp3',-20); cue(wt(19,8),'goat.mp3',-20,dur=1.1,fadeout=0.4)
# the wig, your strand
cue(wt(20,5),'ghost-whispers.mp3',-18,skip=3,dur=e(20)-wt(20,5)+0.2,fadein=0.2,fadeout=0.3); cue(b(21),'skin-rub.mp3',-22,dur=J3-b(21),fadeout=0.05)
cue(J3,'es-hit-scary.mp3',-6,dur=1.0,fadeout=0.5)
# the same smile, the same hand
cue(b(23),'heartbeat-phone.wav',-13,dur=max(0.4,J4-b(23)-0.05),fadein=0.1,fadeout=0.05); cue(J4,'es-hit-scary.mp3',-5,dur=1.0,fadeout=0.5); cue(J4,'es-whisper-swell.mp3',-21,dur=1.1,fadeout=0.3)
cue(wt(24,2)-0.05,'es-creak-long.mp3',-18,skip=1.0,dur=max(0.4,J5-wt(24,2)),fadein=0.05,fadeout=0.05); cue(J5,'tr-boom-deep.mp3',-16)
for k in (1,2,3,4): cue(wt(26,k),'glitch.mp3',-22,dur=0.3,fadeout=0.1)
cue(J6,'es-hit-loud.mp3',-6,dur=0.8,fadeout=0.4); cue(J6+0.02,'js-evil-impact.mp3',-16,dur=1.6,fadeout=0.6)
# the choice
cue(b(28)-0.05,'ding.mp3',-24); cue(b(29)-0.05,'ding.mp3',-24); cue(b(30)-0.05,'ding.mp3',-24)
cue(wt(28,1),'es-scissors.mp3',-6,dur=1.3,fadeout=0.3); cue(wt(28,6),'ghost-whispers.mp3',-20,skip=9,dur=e(28)-wt(28,6),fadein=0.3,fadeout=0.3)
cue(b(29),'es-lighter.mp3',-14); cue(wt(29,1),'es-fire.mp3',-4,dur=e(29)-wt(29,1),fadein=0.2,fadeout=0.5)
cue(wt(30,5),'es-hairdryer.mp3',-28,dur=e(30)-wt(30,5),fadein=0.2,fadeout=0.3); cue(wt(30,8),'pops.mp3',-19)
cue(b(31),'skin-rub.mp3',-24,dur=1.6,fadeout=0.3); cue(wt(32,5),'pops.mp3',-18)
cue(e(32)+0.5,'es-hit-scary.mp3',-14,dur=1.6,fadeout=0.8)
finish([FL,J1,J2,J3,J4,J5,J6])
