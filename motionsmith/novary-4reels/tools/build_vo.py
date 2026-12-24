# One recorded voice for every character -> each quoted character gets its own sound; designed silences before scares.
# usage (from a project folder): python3 build_vo.py audio/vo_plan.json [measure]
# plan: {"ranges": [[a, b, "fx"], ...] (times in vo_t), "gains": {"fx": dB}, "sil": [[t, seconds], ...], "dur_pad": seconds of tail}
import json, subprocess, sys
P = json.load(open(sys.argv[1])); VT = 'assets/vo/vo_t.wav'; SR = 48000
def run(a): subprocess.run(['ffmpeg', '-nostdin', '-y', '-loglevel', 'error'] + a, check=True)
def dur(f): return float(subprocess.run(['ffprobe', '-v', 'error', '-show_entries', 'format=duration', '-of', 'csv=p=0', f], capture_output=True, text=True).stdout)
FX = {
  'lawyer': 'rubberband=pitch=0.8,lowpass=f=5200,aecho=0.8:0.5:40|75:0.3|0.18',            # an old man in a stone room
  'judge':  'rubberband=pitch=0.86,aecho=0.8:0.7:90|180|260:0.45|0.3|0.2',                 # the henna woman, in a vault
  'harza':  'rubberband=pitch=1.04,highpass=f=200,aecho=0.85:0.75:60|120:0.5|0.35',         # the hammam woman, wet echo
  'attar':  'rubberband=pitch=0.78,lowpass=f=6000,aecho=0.7:0.4:30:0.25',                  # the old attar
  'neigh':  'rubberband=pitch=0.9,lowpass=f=6500',                                          # the neighbour's son
  'mother': 'rubberband=pitch=0.94,lowpass=f=6500',                                         # a mother's warm voice
  'saf':    'rubberband=pitch=0.95,lowpass=f=6000,chorus=0.7:0.9:55:0.4:0.25:2,aecho=0.8:0.75:95|190:0.45|0.3',  # the safsari woman
  'bride':  'rubberband=pitch=0.82,lowpass=f=4200,chorus=0.6:0.9:45|62:0.4|0.32:0.3|0.45:2|1.4,aecho=0.8:0.7:80|170:0.45|0.28',  # the burnt bride
  'oldman': 'rubberband=pitch=0.8,lowpass=f=5500,aecho=0.8:0.5:50:0.3',                     # the old man at the door
  'driver': 'rubberband=pitch=0.8,lowpass=f=4800,aecho=0.8:0.4:18|34:0.25|0.15',            # the taxi driver, inside a closed car
  'girl':   'rubberband=pitch=1.3,highpass=f=220,aecho=0.8:0.6:60|130:0.3|0.18',            # the little girl
  'habiba': 'rubberband=pitch=1.07,highpass=f=120,aecho=0.8:0.4:28:0.22',                   # the sweet hairdresser
  'friend': 'rubberband=pitch=1.06,highpass=f=360,lowpass=f=3300,acompressor=threshold=-22dB:ratio=4:attack=5:release=80',  # another girl on the phone
  'mumtel': 'rubberband=pitch=0.92,highpass=f=300,lowpass=f=3600,acompressor=threshold=-22dB:ratio=4:attack=5:release=80',  # your mother on the phone
  'packet': 'rubberband=pitch=1.12,highpass=f=500,chorus=0.6:0.9:40|58:0.4|0.3:0.3|0.5:2|1.5,aecho=0.8:0.7:70|140:0.4|0.25',  # whispering hair
  'double': 'chorus=0.75:0.9:28|41:0.45|0.35:0.25|0.4:1.6|2.1,aecho=0.8:0.5:60:0.25',       # your own voice, twice
  'buyer1': 'rubberband=pitch=0.84,highpass=f=300,lowpass=f=3800',                          # Marketplace buyers
  'buyer2': 'rubberband=pitch=0.95,highpass=f=300,lowpass=f=3800',
  'jinn':   'rubberband=pitch=0.76,lowpass=f=5200,chorus=0.7:0.9:45:0.3:0.25:1.8,aecho=0.8:0.6:70|150:0.3|0.18',  # the sad jinn
  'hannana':'rubberband=pitch=0.88,lowpass=f=6200,aecho=0.8:0.5:55|110:0.28|0.16',          # the henna woman, close
  'phone':  'highpass=f=360,lowpass=f=3300,acompressor=threshold=-22dB:ratio=4:attack=5:release=80',  # on a phone speaker
}
G = P.get('gains', {}); R = sorted(P['ranges']); D = dur(VT); parts = []; p = 0.0
for r in R:
    a, b, k = r[:3]; extra = r[3] if len(r) > 3 else 0
    if a > p: parts.append((p, a, None, 0))
    parts.append((a, b, k, extra)); p = b
parts.append((p, D, None, 0)); f = ''
for i, (a, b, k, extra) in enumerate(parts):
    ch = f'atrim={a:.3f}:{b:.3f},asetpts=PTS-STARTPTS'
    if k: ch += ',' + FX[k] + f',volume={G.get(k, 0) + extra}dB,apad=whole_dur={b - a:.3f},atrim=0:{b - a:.3f}'
    f += f'[0:a]{ch},aresample={SR}[p{i}];'
f += ''.join(f'[p{i}]' for i in range(len(parts))) + f'concat=n={len(parts)}:v=0:a=1,alimiter=limit=0.89:attack=3:release=60:level=disabled[o]'
run(['-i', VT, '-filter_complex', f, '-map', '[o]', '-ar', str(SR), '-ac', '1', 'assets/vo/vo_fx.wav'])
if len(sys.argv) > 2:
    for r in R:
        a, b, k = r[:3]
        o = subprocess.run(['ffmpeg', '-hide_banner', '-ss', str(a), '-t', str(b - a), '-i', 'assets/vo/vo_fx.wav', '-af', 'ebur128', '-f', 'null', '-'], capture_output=True, text=True).stderr
        print(k, a, [l for l in o.split('\n') if 'I:' in l][-1].split()[1])
    o = subprocess.run(['ffmpeg', '-hide_banner', '-ss', '0', '-t', '40', '-i', 'assets/vo/vo_fx.wav', '-af', 'ebur128', '-f', 'null', '-'], capture_output=True, text=True).stderr
    print('narr (0-40)', [l for l in o.split('\n') if 'I:' in l][-1].split()[1]); sys.exit()
SIL = sorted(P.get('sil', [])); cuts = [0.0] + [t for t, _ in SIL] + [D]; lab = []; f = ''
for i in range(len(cuts) - 1):
    f += f'[0:a]atrim={cuts[i]:.3f}:{cuts[i + 1]:.3f},asetpts=PTS-STARTPTS[s{i}];'; lab.append(f'[s{i}]')
    if i < len(SIL): f += f'anullsrc=r={SR}:cl=mono,atrim=0:{SIL[i][1]}[z{i}];'; lab.append(f'[z{i}]')
f += ''.join(lab) + f'concat=n={len(lab)}:v=0:a=1[o]'
run(['-i', 'assets/vo/vo_fx.wav', '-filter_complex', f, '-map', '[o]', '-ar', str(SR), '-ac', '1', 'assets/vo/vo_final.wav'])
sh = lambda t: round(t + sum(d for x, d in SIL if t >= x - 1e-6), 3)
BJ = json.load(open('plan/beats_t.json')); ph = BJ['phrases']
for q in ph:
    q['start'] = sh(q['start']); q['end'] = sh(q['end'])
    for w in q['words']: w['t'] = sh(w['t'])
tot = dur('assets/vo/vo_final.wav')
json.dump(dict(audio='assets/vo/vo_final.wav', duration=tot, sil=SIL, ranges=[(sh(r[0]), sh(r[1]), r[2]) for r in R], phrases=ph), open('plan/beats.json', 'w'), ensure_ascii=False, indent=1)
open('src/beats.js', 'w').write('export const BEATS=' + json.dumps(ph, ensure_ascii=False) + ';\nexport const HOOK=0;\n')
# the mix voice: compressed, levelled, padded to the film length
pad = tot + P.get('dur_pad', 2.8)
run(['-i', 'assets/vo/vo_final.wav', '-af', f'acompressor=threshold=-22dB:ratio=3:attack=4:release=120:makeup=2,volume=5dB,alimiter=limit=0.84:attack=3:release=60:level=disabled,apad=whole_dur={pad:.3f}', '-ar', str(SR), '-ac', '1', 'assets/vo/vo_mix.wav'])
print('final', tot, 'film', round(pad, 3))
