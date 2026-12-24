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

# «الحنّانة» الجزء الرابع
FL=wt(0,7)+0.12; RV=wt(8,2); J1=wt(9,2); DR=wt(17,1)+0.12; MM=wt(19,1); MM2=wt(19,2)+0.05; V=b(27); EN=e(32)+0.2
cue(0.0,'es-miasma.mp3',g('hook',-20),skip=120,dur=b(3)-0.1,fadein=0.3,fadeout=0.4)
cue(b(3),'es-spiral.mp3',g('story',-15),skip=15,dur=b(8)-0.1-b(3),fadein=0.5,fadeout=0.3)
cue(J1+0.7,'es-sleep-forever.mp3',g('brain',-23),skip=40,dur=b(13)-(J1+0.7),fadein=0.6,fadeout=0.4)
cue(b(13),'es-i-cant-see.mp3',g('whisper',-1),skip=0,dur=DR-0.25-b(13),fadein=0.8,fadeout=0.12)
cue(DR+0.6,'es-miasma.mp3',g('mother',-14),skip=60,dur=MM2-0.12-(DR+0.6),fadein=0.4,fadeout=0.12)
cue(MM2+0.9,'es-spiral.mp3',g('bride',-16),skip=40,dur=b(24)-(MM2+0.9),fadein=0.6,fadeout=0.4)
cue(b(24),'es-miasma.mp3',g('line',-15),skip=30,dur=V-b(24),fadein=0.4,fadeout=0.5)
cue(V,'es-sleep-forever.mp3',g('vote',-19),skip=10,dur=D-V,fadein=1.2,fadeout=1.8)
transitions()
# hook: the letters crawl, her face over the tray
cue(0.0,'es-hit-scary.mp3',-16,dur=1.4,fadeout=0.6); cue(0.05,'skin-rub.mp3',-20,dur=1.2,fadeout=0.3); cue(wt(0,6),'snake-hiss.mp3',-26,dur=0.5,fadeout=0.1)
cue(FL-0.02,'es-hit-loud.mp3',-10,dur=0.6,fadeout=0.3); cue(FL,'es-whisper-f.mp3',-20,dur=0.6,fadeout=0.2); cue(FL,'tr-boom-deep.mp3',-18)
cue(b(1),'skin-rub.mp3',-20,dur=e(1)-b(1),fadeout=0.3); cue(wt(2,2)-0.1,'cup-saucer.mp3',-22)
# the parts before
cue(wt(3,8)+0.24,'paper-flip.mp3',-18); cue(wt(3,10),'drips.mp3',-18,dur=1.2,fadeout=0.4); cue(wt(4,4)-0.1,'cards-drop.mp3',-22,dur=0.6,fadeout=0.2)
cue(wt(4,5),'steps-stone.mp3',-16,dur=b(6)-wt(4,5),fadein=0.2,fadeout=0.3); cue(b(5),'wind-eerie.mp3',-28,dur=b(6)-b(5)+0.6,fadein=0.3,fadeout=0.4)
# Habiba, the waiting room, no shadow
cue(b(6)-0.05,'door-creak.mp3',-17,dur=1.2,fadeout=0.4); cue(wt(6,5),'paper-flip.mp3',-20)
cue(b(7),'bulb-buzz.mp3',-28,dur=J1-b(7),fadein=0.3,fadeout=0.1); cue(b(7),'clock-tick.mp3',-25,dur=RV-0.15-b(7),fadeout=0.05)
cue(b(8),'es-creak-long.mp3',-20,dur=RV-b(8),fadein=0.1,fadeout=0.1); cue(RV,'es-hit-scary.mp3',-10,dur=1.2,fadeout=0.6); cue(RV,'tr-boom-deep.mp3',-18)
cue(J1,'es-hit-loud.mp3',-8,dur=0.8,fadeout=0.4); cue(J1+0.02,'js-evil-impact.mp3',-17,dur=1.6,fadeout=0.8)
# the sensible girl, the brain
cue(b(10),'heartbeat-phone.wav',-15,dur=1.2,fadeout=0.3); cue(wt(10,4)-0.15,'bowls-fall.mp3',-20,dur=1.3,fadeout=0.5); cue(wt(10,4)+0.05,'barefoot-run.mp3',-17,dur=1.0,fadeout=0.5)
cue(b(11),'record-scratch.mp3',-20,dur=0.8,fadeout=0.2); cue(wt(11,1),'pops.mp3',-19); cue(b(12),'paper-flip.mp3',-22)
cue(wt(12,4),'cafe-walla.mp3',-28,dur=e(12)-wt(12,4),fadein=0.2,fadeout=0.3); cue(wt(12,7),'clock-tick.mp3',-24,dur=1.4,fadeout=0.3)
# the whisper
cue(b(13),'ghost-whispers.mp3',-21,dur=e(14)-b(13),fadein=0.4,fadeout=0.5); cue(wt(14,3)+0.1,'skin-rub.mp3',-24,dur=0.8,fadeout=0.3); cue(b(16),'es-creak-long.mp3',-22,dur=1.0,fadeout=0.4)
# the mother
cue(b(17),'door-creak.mp3',-15,dur=DR-b(17),fadeout=0.05); cue(DR,'es-hit-scary.mp3',-9,dur=1.4,fadeout=0.6); cue(DR+0.02,'tr-boom-deep.mp3',-16); cue(wt(17,2),'es-fire.mp3',-20,dur=e(17)-wt(17,2),fadein=0.2,fadeout=0.4); cue(wt(17,4),'cup-saucer.mp3',-22)
cue(wt(18,1)-0.05,'pops.mp3',-20,dur=0.3,fadeout=0.1)
cue(b(19),'es-riser-strings.mp3',-22,skip=6.6-(MM2-b(19)),dur=MM2-b(19),fadeout=0.03); cue(MM2,'es-hit-loud.mp3',-5,dur=1.0,fadeout=0.5); cue(MM2,'js-evil-impact.mp3',-13,dur=2.2,fadeout=1.0); cue(MM2+0.02,'tr-boom-deep.mp3',-15)
# looking for a bride
cue(wt(20,2)+0.08,'cards-drop.mp3',-15,dur=0.8,fadeout=0.3); cue(wt(20,3)-0.05,'es-knock-wood.mp3',-14,dur=1.2,fadeout=0.3); cue(wt(20,5)+0.2,'pen-scribble.mp3',0,dur=e(20)-wt(20,5)-0.1,fadeout=0.2)
cue(b(21),'es-whisper-swell.mp3',-22,dur=1.4,fadeout=0.4); cue(wt(21,2),'pen-scribble.mp3',0,dur=0.9,fadeout=0.2)
# the family, the knees, the new line
cue(b(22),'camera-flash.mp3',-20,dur=1.0,fadeout=0.4); cue(wt(22,2),'ding.mp3',-22); cue(wt(22,4),'ding.mp3',-22)
cue(wt(23,2),'heartbeat-phone.wav',-14,dur=1.6,fadeout=0.4); cue(b(24),'skin-rub.mp3',-18,dur=wt(24,3)-b(24),fadeout=0.2); cue(wt(24,4),'tr-boom-deep.mp3',-19)
cue(wt(25,1),'pen-scribble.mp3',0,dur=e(25)-wt(25,1),fadein=0.1,fadeout=0.2); cue(b(26),'pen-scribble.mp3',0,dur=wt(26,2)-b(26),fadeout=0.2); cue(wt(26,3),'es-bells-small.mp3',-22,skip=1.6,dur=1.4,fadeout=0.6)
# the choice
cue(b(28)-0.3,'ding.mp3',-24); cue(b(29)-0.3,'ding.mp3',-24); cue(b(30)-0.3,'ding.mp3',-24)
cue(wt(28,4),'swish-harsh.mp3',-24); cue(wt(28,10),'es-hit-scary.mp3',-16,dur=1.0,fadeout=0.5); cue(wt(29,4),'clock-tick.mp3',-22,dur=wt(29,8)-wt(29,4),fadeout=0.2); cue(wt(29,8),'skin-rub.mp3',-20,dur=1.2,fadeout=0.3)
cue(wt(30,3),'camera-flash.mp3',-26,dur=0.8,fadeout=0.3); cue(wt(30,6),'es-hairdryer.mp3',-29,dur=e(30)-wt(30,6)+0.1,fadein=0.2,fadeout=0.3)
cue(b(32)+0.1,'camera-flash.mp3',-24,dur=0.8,fadeout=0.3); cue(wt(32,6),'pops.mp3',-19)
cue(EN+0.1,'es-hit-scary.mp3',-14,dur=1.6,fadeout=0.8)
finish([FL,RV,J1,DR,MM2])
