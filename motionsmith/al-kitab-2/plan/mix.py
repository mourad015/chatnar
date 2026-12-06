# Mix v1 for Part 2, built like Part 1 v3: effects on their own bus at -6 dB, ducked a further 8 dB under the voice,
# and a rider keeps them >= 8 dB under any spoken word. Cue times are word starts from src/beats.json.
# Run from the project root with the framewright venv. Output: cache/mix/al-kitab-2-mix-pre.wav (pre-loudnorm).
import json, numpy as np, soundfile as sf, librosa, pyloudnorm as pyln
SR = 48000; END = 136.73; N = int(END * SR)
B = json.load(open('src/beats.json'))
def T(lid, word=None, n=0):
    l = next(x for x in B['lines'] if x['id'] == lid)
    return l['start'] if word is None else [w for w in l['words'] if word in w['w']][n]['s']
def load(p):
    a, sr = sf.read(p, dtype='float32', always_2d=True)
    if sr != SR: a = librosa.resample(a.T, orig_sr=sr, target_sr=SR).T
    if a.shape[1] == 1: a = np.repeat(a, 2, 1)
    return a[:, :2]
db = lambda x: 10 ** (x / 20)
meter = pyln.Meter(SR)
mix = np.zeros((N, 2), np.float32)
vo = load('assets/vo/al-kitab-2-vo.wav'); vo_l = meter.integrated_loudness(vo)
mix[:len(vo)] += vo[:N]
# voice envelope (for ducking)
mono = np.abs(vo.mean(1)); hop = 480; env = np.sqrt(np.convolve(mono ** 2, np.ones(2400) / 2400, 'same'))[::hop]
act = (env > db(-38)).astype(float); sm = np.zeros_like(act); s = 0
for i, v in enumerate(act): s = s + (v - s) * (0.5 if v > s else 0.04); sm[i] = s
duck = np.interp(np.arange(N), np.arange(len(sm)) * hop, sm)[:, None]
SIL = T('L13', 'سكتت')  # the screams stop: everything drops out for a beat
MORN = T('L14') - 0.12
# music: same track as Part 1 (series identity), -17 LU, -5 dB under the voice; hard drop at «سكتت», back in the morning
mu = load('assets/music/es-who-is-at-the-window.wav')[:N]; mu = mu * db(vo_l - 17 - meter.integrated_loudness(mu))
t = np.arange(len(mu)) / SR
g = np.interp(t, [0, 1.5, SIL - 0.05, SIL + 0.05, MORN + 0.8, MORN + 3.5, END - 2, END], [0, 1, 1, 0, 0, 0.8, 0.8, 0])
mix[:len(mu)] += mu * g[:, None] * (1 - duck[:len(mu)] * (1 - db(-5)))
# ambience: spooky wind, very low; gone during the morning (birds instead), back at night
wi = load('assets/sfx/wind-ghosts.wav')[:N]; wi = wi * db(vo_l - 30 - meter.integrated_loudness(wi))
t = np.arange(len(wi)) / SR
wg = np.interp(t, [0, 2, SIL - 0.05, SIL + 0.05, T('L17') - 0.5, T('L17') + 1.5, T('L25'), T('L25') + 1, END - 2, END],
               [0, 1, 1, 0, 0, 1, 1, db(5), db(5), 0.5])
mix[:len(wi)] += wi * wg[:, None]
pk = {}
sfx = np.zeros((N, 2), np.float32)
def place(at, f, off=0.0, ln=None, gain=-12, fi=0.02, fo=0.3, loop=False):
    a = pk.setdefault(f, load(f'assets/sfx/{f}.wav')); a = a / (np.abs(a).max() + 1e-9)  # peak-normalised
    if loop:
        reps = int(np.ceil((off + ln) * SR / len(a))) + 1; a = np.concatenate([a] * reps)
    seg = a[int(off * SR): int((off + ln) * SR) if ln else None].copy(); n = len(seg)
    e = np.ones(n); i1 = min(n, max(1, int(fi * SR))); o1 = min(n, max(1, int(fo * SR)))
    e[:i1] *= np.linspace(0, 1, i1); e[-o1:] *= np.linspace(1, 0, o1)
    s0 = int(at * SR); s1 = min(N, s0 + n); sfx[s0:s1] += (seg * e[:, None] * db(gain))[:s1 - s0]
P = place
# hook
P(0.15, 'boom-deep', gain=-8, fo=1.5)                                   # title
P(T('L01', 'احرقو') - 0.2, 'fire', 2.0, 2.4, -15, 0.3, 1.0)               # "احرقو": firelight
# dark: the whispers from Part 1, until the match silences them on «تسكت»
P(T('L02') - 0.1, 'whispers', 0, T('L05', 'تسكت') + 0.25 - T('L02') + 0.1, -17, 0.8, 0.12, loop=True)
P(T('L03') - 0.1, 'drip', gain=-20)        # a drip in the dark room
# three matches: two die, the third catches (flash = strike start + 0.12 in s04_match)
m1 = T('L04', 'أوّل') - 0.1 + 0.12; m2 = T('L04', 'الثانية') - 0.1 + 0.12; m3 = T('L05', 'الثالثة') + 0.05 + 0.12
P(m1 - 0.05, 'match-fail-1', gain=-10, fo=0.3)
P(m2 - 0.34, 'match-fail-2', 0, 1.6, -10, fo=0.4)
P(m3 - 0.40, 'match-light', gain=-9, fo=0.5)
P(T('L05', 'تشعل'), 'fire', 6.0, 36.9 - T('L05', 'تشعل'), -28, 0.8, 0.5, loop=True)  # the match burning in his hand
P(T('L05', 'تسكت') + 0.2, 'boom-low', gain=-12, fo=1.2)                 # the voices stop
# run to the kitchen
P(T('L06', 'تجري') - 0.1, 'footsteps', 0, 2.4, -13, 0.1, 0.5)
# bucket: drop, pour, the match falls → blue eruption on the cut
P(T('L07', 'تحطّو') + 0.25, 'boom-low', gain=-15, fo=0.6)               # book hits the iron
P(T('L07', 'وتصبّ') - 0.1, 'pour', 0.2, 1.9, -13, 0.1, 0.4)
P(37.44 - 1.94, 'ignite-big', gain=-7, fo=1.0)                          # whoosh builds as it falls, peaks on the cut
P(37.44, 'boom-deep', 0, 4.5, -10, fo=1.5)
P(37.6, 'sizzle', 0, SIL - 37.6, -20, 1.0, 0.05, loop=True)              # the cold fire, until «سكتت»
P(T('L09', 'وباردة'), 'stinger-bell', 0, 3.5, -16, fo=1.5)              # "cold"
# pages turn by themselves
for d, f in [(0.0, 'page-turn-1'), (0.45, 'page-turn-2'), (0.95, 'page-turn-1'), (1.6, 'page-turn-2')]:
    P(T('L10', 'تتقلّب') + d, f, gain=-14)
P(T('L10', 'يقرى'), 'whispers', 9.0, 1.6, -21, 0.3, 0.8)                 # someone reading
# skin cover blistering
P(T('L11', 'يتكمّش') - 0.1, 'sizzle', 6.0, 3.5, -14, 0.3, 1.2)
P(T('L11', 'لحم'), 'boom-low', gain=-14, fo=1.0)
# screams: one, then many, cut dead on «سكتت»
P(T('L12', 'صياح') - 0.25, 'screams', 13.2, 2.4, -14, 0.2, 0.6)
P(T('L13', 'برشا') - 0.2, 'screams', 55.6, SIL - T('L13', 'برشا') + 0.2, -10, 0.4, 0.04)
P(SIL, 'boom-deep', 0, 5.0, -8, fo=2.0)
# morning: birds and the city, shutters
P(MORN, 'morning', 2.0, T('L17') - MORN, -22, 1.5, 1.2)
P(T('L15', 'تحلّ') - 0.1, 'shutter', gain=-11, fo=0.4)
# night: heartbeat under the burning hand, switch, the letters
P(T('L17', 'بحرقان'), 'heartbeat', 0, T('L18') - T('L17', 'بحرقان'), -17, 1.0, 0.8)
P(T('L17', 'بحرقان'), 'sizzle', 2.0, 2.5, -19, 0.4, 1.0)
P(T('L18', 'الضو') - 0.15 - 1.06, 'switch', 0.5, 1.2, -9, fo=0.2)      # click lands as the light comes on
P(T('L18', 'حروف') - 0.1, 'stinger-bell', 0, 4.0, -15, fo=1.5)
P(T('L19') - 0.05, 'page-turn-2', gain=-14)                              # match cut to the book's script
# mirror and the crawl
P(T('L20') - 0.1, 'footsteps', 4.0, 1.6, -14, 0.05, 0.4)
P(T('L21'), 'riser', 4.0, T('L22') - T('L21'), -16, 1.0, 0.2)            # letters crawl up the arm
P(T('L21'), 'whispers', 4.0, T('L22') - T('L21'), -22, 1.0, 0.5)
P(T('L21', 'لرقبتك') - 0.15, 'boom-low', gain=-14, fo=0.8)             # cut to the neck
P(T('L22', 'تفهم'), 'boom-deep', 0, 4.0, -11, fo=1.5)
P(T('L22', 'بدّل'), 'stinger-evil', 0, 4.0, -15, fo=1.5)
# the sentence
P(T('L24') - 0.05, 'whispers', 6.0, T('L25') - T('L24'), -15, 0.3, 0.8)
P(T('L24', 'يولّي') - 0.05, 'boom-deep', 0, 5.0, -7, fo=1.5)
P(T('L24', 'يولّي'), 'stinger-evil', 0, 4.0, -10, fo=1.5)
# 3 a.m. knock (single knocks placed on the door jolts in s25_door), clock
k0 = T('L25', 'يدقّ')
for kt in (k0 - 0.05, k0 + 0.3, k0 + 0.62): P(kt - 0.02, 'knock', 0.0, 0.25, -7, 0.003, 0.08)
P(T('L26') - 0.12, 'clock', 2.0, T('L27') - T('L26'), -12, 0.05, 0.2)
# peephole, the guard
P(T('L27', 'الشيباني'), 'stinger-bell', 0, 4.0, -13, fo=1.5)
P(T('L28', 'بيض'), 'boom-deep', 0, 4.5, -9, fo=1.5)
P(T('L29') - 0.1, 'breath-scared', 0, 2.5, -15, 0.2, 1.0)
P(T('L29', 'الكتاب') + 0.5, 'stinger-evil', 0, 5.0, -9, fo=2.0)
# the choice
P(T('L30') - 0.2, 'heartbeat', 20.0, END - T('L30') + 0.2, -14, 0.8, 1.5)
SFX_TRIM, SFX_DUCK = -6, -8
bus = sfx * db(SFX_TRIM) * (1 - duck * (1 - db(SFX_DUCK)))
# rider: where the voice is active, cap effects at voice -8 dB (fast attack, 300 ms release)
hop2 = 480; k = np.ones(5760) / 5760
rms = lambda x: np.sqrt(np.convolve((x ** 2).mean(1), k, 'same')[::hop2])
vr = rms(np.pad(vo[:N], ((0, max(0, N - len(vo))), (0, 0)))); br = rms(bus)
want = np.where(vr > db(-42), np.minimum(1, vr * db(-8) / (br + 1e-9)), 1.0)
want = np.minimum(want, np.minimum(np.roll(want, 6), np.roll(want, -6)))
gs = np.empty_like(want); s_ = 1.0
for i, v in enumerate(want): s_ = v if v < s_ else s_ + (v - s_) * 0.033; gs[i] = s_
bus *= np.interp(np.arange(N), np.arange(len(gs)) * hop2, gs)[:, None].astype(np.float32)
mix += bus
# check (50 ms blocks where the voice speaks): how often bed+fx come within 6 dB of it, or above it
vp = np.pad(vo[:N], ((0, max(0, N - len(vo))), (0, 0))); bed = mix - vp
w = int(0.05 * SR); n6 = n0 = nv = 0
for i in range(0, N - w, w):
    v = np.sqrt((vp[i:i+w] ** 2).mean())
    if v < db(-35): continue
    nv += 1; b = np.sqrt((bed[i:i+w] ** 2).mean())
    n6 += b > v * db(-6); n0 += b > v
print(f'speech blocks {nv} · bed+fx within 6 dB {n6} ({100*n6/nv:.1f}%) · above voice {n0} ({100*n0/nv:.1f}%)')
sf.write('cache/mix/al-kitab-2-mix-pre.wav', mix, SR, subtype='FLOAT')
print('VO', round(vo_l, 1), 'LUFS · mix', round(meter.integrated_loudness(mix), 1), 'LUFS · peak', round(20 * np.log10(np.abs(mix).max()), 1), 'dBFS')
