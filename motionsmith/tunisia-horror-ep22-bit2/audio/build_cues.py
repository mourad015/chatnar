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

# «البيت بلاش», part 2
FL=wt(0,9)+0.05; J0=wt(6,2)+0.1; J1=wt(20,4)-0.02; J2=wt(22,1); J3=wt(28,2)+0.1; J4=wt(37,9)
# ---- music: every section stops just before its scare
cue(0.0,'es-miasma.mp3',g('hook',-20),skip=120,dur=FL-0.08,fadein=0.2,fadeout=0.06)
cue(FL+0.6,'es-miasma.mp3',g('hook2',-20),skip=126,dur=b(3)-0.1-(FL+0.6),fadein=0.3,fadeout=0.4)
cue(b(3),'es-spiral.mp3',g('story',-15),skip=15,dur=J0-0.35-b(3),fadein=0.5,fadeout=0.12)
cue(b(8),'es-spiral.mp3',g('brain',-15),skip=50,dur=b(10)-0.2-b(8),fadein=0.4,fadeout=0.3)
cue(b(10),'es-miasma.mp3',g('list',-15),skip=30,dur=b(15)-0.1-b(10),fadein=0.8,fadeout=0.4)
cue(b(15)+0.4,'es-sleep-forever.mp3',g('call',-20),skip=10,dur=b(18)+0.3-(b(15)+0.4),fadein=0.8,fadeout=0.15)
cue(b(19),'es-i-cant-see.mp3',g('comb',-4),skip=30,dur=J1-0.4-b(19),fadein=0.8,fadeout=0.12)
cue(J2+1.3,'es-sleep-forever.mp3',g('bride',-19),skip=45,dur=J3-0.35-(J2+1.3),fadein=0.8,fadeout=0.12)
cue(J3+1.0,'es-miasma.mp3',g('groom',-14),skip=60,dur=b(31)-0.3-(J3+1.0),fadein=0.8,fadeout=0.3)
cue(wt(31,2),'es-spiral.mp3',g('sara',-15),skip=80,dur=b(35)-0.1-wt(31,2),fadein=0.5,fadeout=0.4)
cue(b(35),'es-i-cant-see.mp3',g('vote',-4),skip=70,dur=J4-0.3-b(35),fadein=0.6,fadeout=0.12)
cue(b(38),'es-sleep-forever.mp3',g('end',-19),skip=10,dur=D-b(38),fadein=0.6,fadeout=1.8)
transitions()
# ---- the hook: your hand, the wet name, the face
cue(0.0,'es-hit-scary.mp3',-17,dur=1.4,fadeout=0.6); cue(0.0,'drips.mp3',-20,skip=4,dur=FL-0.05,fadeout=0.05); cue(wt(0,4),'ghost-whispers.mp3',-24,dur=max(0.4,FL-wt(0,4)-0.06),fadein=0.2,fadeout=0.05)
cue(FL-0.02,'es-hit-loud.mp3',-10,dur=0.6,fadeout=0.3); cue(FL,'es-whisper-f.mp3',-20,dur=0.6,fadeout=0.2); cue(FL,'tr-boom-deep.mp3',-18)
cue(b(1),'drips.mp3',-15,skip=20,dur=e(1)-b(1),fadein=0.1,fadeout=0.3); cue(b(2),'heartbeat-phone.wav',-22,dur=wt(2,3)-0.1-b(2),fadein=0.1,fadeout=0.1); cue(wt(2,4),'es-whisper-swell.mp3',-20,dur=1.1,fadeout=0.3)
# ---- last time
cue(b(3),'steps-stone.mp3',-20,dur=wt(3,4)-b(3),fadeout=0.2); cue(wt(3,6),'pops.mp3',-23); cue(wt(3,7),'es-key-turn.mp3',-17); cue(wt(3,8),'door-creak.mp3',-20,dur=1.4,fadeout=0.4)
cue(wt(4,3),'dark-thud.mp3',-24,dur=1.0,fadeout=0.4); cue(wt(4,8),'pen-scribble.mp3',-10,dur=0.9,fadeout=0.2)
# ---- the door shuts by itself, then the bolt
cue(b(5),'wind-eerie.mp3',-27,dur=J0-0.3-b(5),fadein=0.4,fadeout=0.1); cue(b(6),'es-creak-long.mp3',-17,dur=J0-0.1-b(6),fadein=0.05,fadeout=0.05)
cue(J0,'door-slam.mp3',-8,dur=1.4,fadeout=0.5); cue(J0,'tr-boom-dark.mp3',-16,dur=2.0,fadeout=0.8); cue(wt(6,3)+0.1,'key-lock.mp3',-13,dur=1.0,fadeout=0.3)
cue(b(7),'heartbeat-phone.wav',-22,dur=wt(7,4)-b(7),fadein=0.2,fadeout=0.05); cue(wt(7,4)+0.05,'scream.mp3',-21,dur=max(0.4,b(8)-0.1-wt(7,4)),fadeout=0.08)
# ---- the Tunisian brain
cue(b(8)-0.05,'record-scratch.mp3',-20,dur=0.8,fadeout=0.2); cue(b(9),'es-lighter.mp3',-18); cue(wt(9,1),'skin-rub.mp3',-26,dur=0.7,fadeout=0.2); cue(wt(9,3),'es-chest-creak.mp3',-22,dur=1.0,fadeout=0.3); cue(wt(9,4),'pops.mp3',-20)
cue(wt(9,5),'bulb-buzz.mp3',-27,dur=wt(9,7)-wt(9,5),fadeout=0.1); cue(wt(9,6),'drips.mp3',-16,skip=8,dur=wt(9,7)-wt(9,6),fadeout=0.1); cue(wt(9,9),'coins-drop.mp3',-24,dur=0.8,fadeout=0.3)
# ---- the list
cue(b(10),'es-fire.mp3',-29,skip=10,dur=b(14)-b(10),fadein=0.6,fadeout=0.4); cue(wt(10,2),'paper-flip.mp3',-18)
for i in range(5): cue(wt(10,6)+i*0.19,'pen-scribble.mp3',-12,skip=0.3*i,dur=0.18,fadeout=0.05)
cue(wt(10,9),'drips.mp3',-17,skip=30,dur=1.0,fadeout=0.3); cue(wt(10,10),'tr-boom-deep.mp3',-22)
cue(wt(11,1),'pen-scribble.mp3',-8,dur=0.5,fadeout=0.1); cue(wt(12,1),'pen-scribble.mp3',-8,skip=1.2,dur=0.5,fadeout=0.1)
cue(wt(13,1)+0.26,'girls-laugh.mp3',-27,dur=e(13)-wt(13,1)-0.26,fadein=0.1,fadeout=0.3)
# ---- the comment, the call
cue(b(14)+0.1,'swish-bright.mp3',-24); cue(wt(14,5),'join-chime.mp3',-23,dur=1.0,fadeout=0.4)
cue(b(15),'es-ringback.mp3',-24,dur=max(0.5,wt(15,1)-b(15)),fadeout=0.05); cue(wt(15,1)+0.1,'pops.mp3',-24); cue(wt(15,3),'crying.mp3',-22,dur=b(16)-0.05-wt(15,3),fadein=0.1,fadeout=0.2)
cue(wt(16,5),'pen-scribble.mp3',-14,dur=wt(16,7)+0.1-wt(16,5),fadeout=0.1); cue(e(16),'crying.mp3',-26,skip=6,dur=max(0.3,b(17)-e(16)+0.4),fadein=0.05,fadeout=0.2)
cue(wt(17,5),'es-whisper-swell.mp3',-24,dur=1.2,fadeout=0.4); cue(wt(18,1),'glitch.mp3',-22,dur=0.4,fadeout=0.1); cue(wt(18,5),'pops.mp3',-21)
# ---- the comb: on the wall, then nothing, then behind your head
cue(b(19)+0.2,'skin-rub.mp3',-20,dur=2.0,fadein=0.2,fadeout=0.4); cue(wt(19,6),'skin-rub.mp3',-14,dur=b(20)-wt(19,6)+0.2,fadein=0.1,fadeout=0.2)
cue(J1,'es-hit-scary.mp3',-9,dur=1.2,fadeout=0.5); cue(J1,'tr-boom-deep.mp3',-16); cue(J1+0.1,'skin-rub.mp3',-14,dur=1.0,fadeout=0.2)
cue(b(21),'heartbeat-phone.wav',-19,dur=b(22)-b(21),fadein=0.2,fadeout=0.1); cue(wt(21,5),'es-whisper-f.mp3',-22,dur=0.9,fadeout=0.3); cue(b(22)+0.35,'swish-harsh.mp3',-26)
# ---- the old man with the candle
cue(J2,'es-hit-loud.mp3',-7,dur=0.8,fadeout=0.4); cue(J2+0.02,'js-evil-impact.mp3',-16,dur=1.8,fadeout=0.7); cue(wt(22,4),'es-key-turn.mp3',-18); cue(wt(22,5),'es-fire.mp3',-21,skip=2,dur=e(23)-wt(22,5),fadein=0.2,fadeout=0.4)
# ---- 1987
cue(wt(24,2),'wedding-cheer.mp3',-28,dur=wt(24,4)-wt(24,2),fadein=0.2,fadeout=0.2); cue(wt(24,5),'es-knock-wood.mp3',-20,dur=0.9,fadeout=0.2); cue(wt(24,9),'paper-flip.mp3',-21)
cue(b(25),'whoosh-reverse.mp3',-26,dur=max(0.4,wt(25,1)-b(25)),fadeout=0.1); cue(wt(25,1)+0.3,'candle-out.mp3',-15); cue(wt(25,1)+0.4,'es-fire.mp3',-17,skip=12,dur=1.2,fadein=0.05,fadeout=0.4); cue(wt(25,2),'door-creak.mp3',-20,dur=1.2,fadeout=0.4); cue(wt(25,3),'wind-eerie.mp3',-21,dur=b(26)-wt(25,3),fadein=0.2,fadeout=0.5)
# ---- the corridor
cue(b(26),'bulb-buzz.mp3',-29,dur=e(27)-b(26),fadein=0.3,fadeout=0.3); cue(wt(26,2)-0.05,'anklet-steps.wav',-17,dur=min(3.6,b(27)+0.6-wt(26,2)),fadeout=0.6); cue(wt(27,2),'ghost-whispers.mp3',-22,skip=6,dur=e(27)-wt(27,2),fadein=0.3,fadeout=0.3)
# ---- under the burnous
cue(b(28),'skin-rub.mp3',-22,dur=1.0,fadein=0.1,fadeout=0.2); cue(J3,'es-hit-scary.mp3',-10,dur=1.0,fadeout=0.5); cue(J3,'tr-boom-dark.mp3',-16); cue(J3+0.2,'es-fire.mp3',-20,skip=20,dur=e(28)-J3-0.2,fadein=0.1,fadeout=0.4)
cue(wt(29,3),'pen-scribble.mp3',-13,dur=0.8,fadeout=0.1); cue(wt(29,5),'barefoot-run.mp3',-19,dur=wt(29,6)-wt(29,5),fadeout=0.15); cue(wt(29,6),'wind-eerie.mp3',-24,dur=b(30)-wt(29,6),fadein=0.2,fadeout=0.4)
cue(b(30),'heartbeat-phone.wav',-20,dur=wt(30,3)-b(30),fadein=0.1,fadeout=0.2); cue(wt(30,8),'key-lock.mp3',-19,dur=0.9,fadeout=0.3); cue(wt(30,10),'drips.mp3',-16,skip=40,dur=1.0,fadeout=0.4)
# ---- سارة, and the house that posts for you
cue(wt(31,1),'phone-buzz.wav',-20,dur=1.0,fadeout=0.2); cue(wt(31,2),'msg-tone.mp3',-18); cue(wt(33,1),'record-scratch.mp3',-24,dur=0.6,fadeout=0.2)
cue(wt(34,2),'join-chime.mp3',-24,dur=0.9,fadeout=0.4); cue(wt(34,3),'pen-scribble.mp3',-16,skip=2,dur=1.6,fadeout=0.3); cue(wt(34,7),'es-whisper-f.mp3',-22,skip=2,dur=0.8,fadeout=0.3)
# ---- the choice
for i in (36,37,38): cue(b(i)-0.05,'ding.mp3',-24)
cue(wt(36,1),'pen-scribble.mp3',-12,dur=1.0,fadeout=0.1); cue(wt(36,7),'pops.mp3',-21); cue(wt(37,1)-0.4,'es-fire.mp3',-17,skip=5,dur=wt(37,3)-wt(37,1)+0.4,fadein=0.2,fadeout=0.2); cue(wt(37,3),'barefoot-run.mp3',-19,skip=2,dur=0.9,fadeout=0.2)
cue(wt(37,5),'ghost-whispers.mp3',-21,skip=9,dur=J4-0.1-wt(37,5),fadein=0.2,fadeout=0.05); cue(J4,'es-hit-scary.mp3',-9,dur=1.0,fadeout=0.5); cue(J4,'tr-boom-deep.mp3',-17)
cue(wt(38,2),'camera-flash.mp3',-19,dur=1.2,fadeout=0.4); cue(wt(38,6),'pops.mp3',-20)
cue(wt(40,2),'msg-tone.mp3',-19); cue(e(40)+0.45,'es-hit-scary.mp3',-14,dur=1.6,fadeout=0.8)
finish([FL,J0,J1,J2,J3,J4])
