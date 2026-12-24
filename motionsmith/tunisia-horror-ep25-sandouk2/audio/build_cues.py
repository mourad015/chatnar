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

# «صندوق العروسة», part 2
FL=wt(0,6)+0.05; J0=wt(11,3); J1=wt(25,7); J2=wt(26,2); J3=b(18)
cue(0.0,'es-miasma.mp3',g('hook',-20),skip=120,dur=b(3)-0.1,fadein=0.3,fadeout=0.4)
cue(b(3),'es-spiral.mp3',g('story',-15),skip=15,dur=b(6)-b(3),fadein=0.5,fadeout=0.5)
cue(b(6),'es-spiral.mp3',g('market',-13),skip=48,dur=e(10)+0.1-b(6),fadein=0.2,fadeout=0.12) # the chat, then hard silence
cue(b(13),'es-spiral.mp3',g('brain',-15),skip=40,dur=b(16)-0.1-b(13),fadein=0.4,fadeout=0.3)
cue(wt(16,3),'es-sleep-forever.mp3',g('sleep',-23),skip=40,dur=b(17)-0.1-wt(16,3),fadein=0.5,fadeout=0.2)
cue(b(17),'drone-deep.mp3',-26,skip=20,dur=J3-0.25-b(17),fadein=0.6,fadeout=0.1)
cue(J3+0.9,'es-miasma.mp3',g('anklet',-15),skip=30,dur=b(20)-(J3+0.9),fadein=0.6,fadeout=0.4)
cue(b(20),'es-i-cant-see.mp3',g('secret',-4),skip=0,dur=b(24)-b(20),fadein=0.8,fadeout=0.5)
cue(b(24),'es-miasma.mp3',g('photo',-14),skip=60,dur=J1-0.3-b(24),fadein=0.6,fadeout=0.12)
cue(b(27),'es-sleep-forever.mp3',g('vote',-19),skip=10,dur=D-b(27),fadein=1.2,fadeout=1.8)
transitions()
# hook: knocks, then the veil at the lens
cue(0.0,'es-hit-scary.mp3',-16,dur=1.4,fadeout=0.6); cue(wt(0,2)-0.03,'es-fist-knocks.mp3',-13,dur=min(1.1,FL-wt(0,2)-0.1),fadeout=0.1); cue(wt(0,4),'ghost-whispers.mp3',-23,dur=max(0.4,FL-wt(0,4)-0.05),fadein=0.1,fadeout=0.05)
cue(FL-0.02,'es-hit-loud.mp3',-10,dur=0.6,fadeout=0.3); cue(FL,'es-whisper-f.mp3',-20,dur=0.6,fadeout=0.2); cue(FL,'tr-boom-deep.mp3',-18)
cue(b(1),'door-creak.mp3',-20,dur=1.2,fadeout=0.4); cue(wt(1,5),'ding.mp3',-24); cue(wt(2,4),'pops.mp3',-19); cue(wt(2,5)+0.12,'swish-bright.mp3',-24,dur=0.4,fadeout=0.2)
# last time
cue(wt(3,4),'es-chest-creak.mp3',-20,dur=1.1,fadeout=0.3); cue(wt(3,7),'pen-scribble.mp3',-14,dur=0.7,fadeout=0.2); cue(wt(3,9),'es-fire.mp3',-14,dur=e(3)-wt(3,9)+0.2,fadein=0.1,fadeout=0.4)
# the listing
cue(wt(4,2),'camera-flash.mp3',-20); cue(b(5),'typing.mp3',-24,dur=wt(5,3)-b(5),fadeout=0.2); cue(wt(5,3),'typing.mp3',-24,skip=1.0,dur=0.9,fadeout=0.2)
# the buyers: one tone for each message, faster and faster
for i in (6,7,9,10): cue(b(i)-0.05,'msg-tone.mp3',-18)
cue(b(8)-0.05,'pops.mp3',-20); cue(b(6)-0.3,'phone-buzz.wav',-24,dur=0.5,fadeout=0.2); cue(b(9)-0.3,'es-vibrate.mp3',-24,dur=0.5,fadeout=0.2)
cue(b(10)+0.45,'dark-thud.mp3',-17) # your forehead on the lid
# eleven at night
cue(wt(11,1)-0.03,'es-fist-knocks.mp3',-11,dur=min(1.2,J0-wt(11,1)-0.05),fadeout=0.05)
cue(J0-0.05,'es-creak-long.mp3',-17,dur=1.5,fadein=0.05,fadeout=0.4); cue(J0,'es-hit-scary.mp3',-9,dur=1.1,fadeout=0.5); cue(J0,'tr-boom-deep.mp3',-17)
cue(wt(11,6),'es-fire.mp3',-20,skip=4,dur=b(13)-wt(11,6),fadein=0.3,fadeout=0.3); cue(b(12)-0.1,'es-whisper-swell.mp3',-22,dur=1.4,fadeout=0.4)
# the Tunisian brain
cue(b(13),'es-key-turn.mp3',-20,dur=0.45,fadeout=0.1); cue(b(14),'record-scratch.mp3',-20,dur=0.9,fadeout=0.2); cue(wt(14,1),'pops.mp3',-19)
cue(wt(15,2),'es-engine-idle.mp3',-22,dur=wt(15,5)-wt(15,2),fadein=0.1,fadeout=0.2); cue(wt(15,3),'coins-drop.mp3',-23,dur=0.9,fadeout=0.3); cue(wt(15,5),'steps-stone.mp3',-18,dur=1.2,fadeout=0.3)
# the handbag
cue(b(16),'es-chest-creak.mp3',-18,dur=1.2,fadeout=0.3); cue(wt(16,2),'whoosh-reverse.mp3',-24,dur=0.8,fadeout=0.2); cue(wt(16,4)+0.1,'snore.mp3',-22,dur=1.6,fadein=0.1,fadeout=0.3)
# three in the morning
cue(b(17),'clock-tick.mp3',-22,dur=wt(17,3)-b(17),fadeout=0.1); cue(wt(17,3)-0.05,'anklet-steps.wav',-15,dur=min(3.0,J3-0.15-wt(17,3)),fadeout=0.12)
cue(J3,'es-hit-scary.mp3',-7,dur=1.1,fadeout=0.5); cue(J3,'tr-boom-dark.mp3',-16); cue(wt(18,1),'es-fist-single.mp3',-14)
cue(b(19),'heartbeat-phone.wav',-22,dur=e(19)-b(19),fadein=0.3,fadeout=0.3); cue(wt(19,2)+0.1,'key-lock.mp3',-14); cue(wt(19,4),'skin-rub.mp3',-22,dur=0.9,fadeout=0.3); cue(wt(19,6)+0.05,'es-bells-small.mp3',-20,skip=1.6,dur=1.2,fadeout=0.5)
# 1987
cue(wt(21,1),'wedding-cheer.mp3',-28,dur=e(21)-wt(21,1),fadein=0.4,fadeout=0.4); cue(wt(22,1)+0.35,'barefoot-run.mp3',-16,dur=max(0.6,wt(22,3)-wt(22,1)-0.3),fadeout=0.2)
cue(wt(22,6),'es-whisper-swell.mp3',-24,dur=1.2,fadeout=0.4); cue(b(23)+0.2,'pen-scribble.mp3',-11,dur=0.7,fadeout=0.2); cue(wt(23,3),'pen-scribble.mp3',-9,dur=0.7,fadeout=0.2); cue(wt(23,5)+0.18,'pen-scribble.mp3',-8,dur=0.7,fadeout=0.2)
# the bill, the photo
cue(wt(24,2),'ding.mp3',-25); cue(wt(24,3)+0.1,'paper-flip.mp3',-17); cue(wt(24,5),'coins-drop.mp3',-23,dur=0.9,fadeout=0.3)
cue(b(25)+0.1,'skin-rub.mp3',-17,dur=1.0,fadeout=0.3); cue(b(25),'es-bells-small.mp3',-27,skip=1.6,dur=1.4,fadeout=0.5); cue(wt(25,5),'heartbeat-phone.wav',-14,dur=max(0.4,J1-wt(25,5)-0.08),fadein=0.1,fadeout=0.05)
cue(J1,'es-hit-loud.mp3',-6,dur=0.8,fadeout=0.4); cue(J1+0.02,'js-evil-impact.mp3',-15,dur=1.6,fadeout=0.6)
cue(b(26),'es-fire.mp3',-20,skip=8,dur=J2-b(26),fadein=0.15,fadeout=0.05); cue(J2,'es-hit-scary.mp3',-8,dur=1.1,fadeout=0.5); cue(J2,'tr-boom-deep.mp3',-16)
# the choice
cue(b(28)-0.05,'ding.mp3',-24); cue(b(29)-0.05,'ding.mp3',-24); cue(b(30)-0.05,'ding.mp3',-24)
cue(wt(28,1),'key-lock.mp3',-17); cue(wt(28,4),'es-fire.mp3',-22,skip=12,dur=e(28)-wt(28,4),fadein=0.3,fadeout=0.4)
cue(wt(29,4)-0.2,'es-whisper-swell.mp3',-21,dur=1.5,fadeout=0.4); cue(wt(30,3),'tube-hum.mp3',-30,dur=e(30)-wt(30,3),fadein=0.2,fadeout=0.3); cue(wt(30,6),'es-bells-small.mp3',-22,skip=1.6,dur=1.0,fadeout=0.4)
cue(b(31),'es-whisper-f.mp3',-25,dur=0.9,fadeout=0.3); cue(wt(32,3),'typing.mp3',-22,dur=wt(32,6)-wt(32,3),fadeout=0.15); cue(wt(32,6),'es-whisper-swell.mp3',-22,dur=1.2,fadeout=0.4)
cue(e(32)+0.3,'es-hit-scary.mp3',-14,dur=1.6,fadeout=0.8)
finish([FL,J0,J1,J2,J3])
