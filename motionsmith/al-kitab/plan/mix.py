# Mix v3: as v2, but effects go on their own bus: -6 dB, ducked a further 8 dB under the voice, and a rider keeps them >= 8 dB under any spoken word.
# Run from the project root with the framewright venv. Output: cache/mix/al-kitab-mix-v3-pre.wav (pre-loudnorm).
import numpy as np, soundfile as sf, librosa, pyloudnorm as pyln
SR = 48000; END = 152.51; N = int(END * SR)
def load(p):
    a, sr = sf.read(p, dtype='float32', always_2d=True)
    if sr != SR: a = librosa.resample(a.T, orig_sr=sr, target_sr=SR).T
    if a.shape[1] == 1: a = np.repeat(a, 2, 1)
    return a[:, :2]
db = lambda x: 10 ** (x / 20)
meter = pyln.Meter(SR)
mix = np.zeros((N, 2), np.float32)
vo = load('assets/vo/al-kitab-vo.wav'); vo_l = meter.integrated_loudness(vo)
mix[:len(vo)] += vo[:N]
# voice envelope (for ducking): RMS over 50 ms, attack fast / release slow
mono = np.abs(vo.mean(1)); hop = 480; env = np.sqrt(np.convolve(mono ** 2, np.ones(2400) / 2400, 'same'))[::hop]
act = (env > db(-38)).astype(float); sm = np.zeros_like(act); s = 0
for i, v in enumerate(act): s = s + (v - s) * (0.5 if v > s else 0.04); sm[i] = s
duck = np.interp(np.arange(N), np.arange(len(sm)) * hop, np.pad(sm, (0, 0)))[:, None]
duck = np.pad(duck, ((0, max(0, N - len(duck))), (0, 0)))[:N]
# music: −17 LU under the voice, a further 5 dB down while she/he speaks, 1.5 s fade in, 2 s fade out
mu = load('assets/music/es-who-is-at-the-window.wav')[:N]; mu = mu * db(vo_l - 17 - meter.integrated_loudness(mu))
g = np.ones(len(mu)); fi = int(1.5 * SR); g[:fi] = np.linspace(0, 1, fi); fo = int(2.0 * SR); g[-fo:] *= np.linspace(1, 0, fo)
mix[:len(mu)] += mu * g[:, None] * (1 - duck[:len(mu)] * (1 - db(-5)))
# ambience: spooky wind, very low, rises in the dark scenes (119–139.6 s)
wi = load('assets/sfx/wind-ghosts.wav')[:N]; wi = wi * db(vo_l - 30 - meter.integrated_loudness(wi))
t = np.arange(len(wi)) / SR; wg = np.interp(t, [0, 2, 118, 120, 138, 141, END], [0, 1, 1, db(9), db(9), 1, 0.6])
mix[:len(wi)] += wi * wg[:, None]
pk = {}
sfx = np.zeros((N, 2), np.float32)  # v3: effects on their own bus, lowered and ducked under the voice
def place(at, f, off=0.0, ln=None, gain=-12, fi=0.02, fo=0.3, loop=False):
    a = pk.setdefault(f, load(f'assets/sfx/{f}.wav')); a = a / (np.abs(a).max() + 1e-9)  # peak-normalised
    if loop:
        reps = int(np.ceil((off + ln) * SR / len(a))) + 1; a = np.concatenate([a] * reps)
    seg = a[int(off * SR): int((off + ln) * SR) if ln else None].copy(); n = len(seg)
    e = np.ones(n); i1 = max(1, int(fi * SR)); o1 = max(1, int(fo * SR)); e[:i1] *= np.linspace(0, 1, min(i1, n))[:min(i1, n)] if i1 <= n else 1; e[-o1:] *= np.linspace(1, 0, o1) if o1 <= n else 1
    s0 = int(at * SR); s1 = min(N, s0 + n); sfx[s0:s1] += (seg * e[:, None] * db(gain))[:s1 - s0]
P = place
P(0.15, 'boom-deep', gain=-8, fo=1.5)                       # title
P(4.85, 'fire', 2.0, 2.6, -16, 0.3, 1.2)                    # "أحرقو"
P(7.3, 'footsteps', 0, 3.0, -16, 0.3, 0.8)                  # archive
P(10.3, 'door-dungeon', 0, 4.5, -13, fo=1.5)                # vault
P(16.2, 'boom-low', gain=-13, fo=1.0)                       # "صندوق حديد"
P(19.2, 'metal-squeak', 0, 2.2, -13, fo=0.5)                # "تحلّو"
P(20.3, 'stinger-bell', 0, 4.0, -14, fo=1.5)                # "كتاب واحد"
P(22.9, 'leather-creak', 0, 2.0, -15, fo=0.6)               # "تحسّو"
P(27.3, 'boom-deep', 0, 5.0, -9, fo=1.5)                    # "عبد ميّت"
P(35.05, 'match', gain=-11, fo=0.4)                         # "تشعل"
P(35.4, 'fire', 0, 118.1 - 35.4, -30, 1.0, 0.4, loop=True)  # lamp burning until it dies
P(36.7, 'leather-creak', 3.0, 1.5, -15, fo=0.4)             # "وتحلّ الكتاب"
P(37.1, 'page-turn-1', gain=-12)
P(44.4, 'drip', gain=-12)                                   # "الدم"
P(52.8, 'whispers', 0, 3.0, -18, 0.5, 1.0)                  # "الشياطين"
P(59.8, 'boom-deep', 0, 5.0, -9, fo=1.5)                    # "السيّد الأعظم"
P(60.6, 'stinger-evil', 0, 5.0, -13, fo=1.5)                # its eyes open
P(64.3, 'page-turn-2', gain=-11)                            # "تقلّب ورقة"
P(67.5, 'riser', 0, 5.6, -15, 0.5, 0.3)                     # ears ringing → pull
P(72.4, 'boom-low', gain=-12, fo=1.0)                        # "يسحب فيك"
P(75.4, 'page-turn-1', gain=-12)                            # blank page
P(78.2, 'stinger-bell', 0, 4.0, -12, fo=1.5)                # "عين"
P(82.6, 'whispers', 3.0, 2.5, -20, 0.4, 0.8)                # "تغزرلك"
P(86.7, 'whispers', 6.0, 3.5, -16, 0.4, 1.0)                # the sentence
P(88.95, 'boom-deep', 0, 5.0, -7, fo=1.5)                   # "العهد"
P(90.4, 'heartbeat', 0, 9.8, -10, 0.3, 2.0)                 # "قلبك يدقّ"
P(95.7, 'page-turn-2', gain=-11)                            # last page
P(97.5, 'breath-scared', 0, 3.5, -13, fo=1.2)               # "نفسك يتقصّ"
P(100.3, 'riser', 8.5, 11.5, -16, 2.0, 0.2)                 # build to the name
P(104.8, 'drip', gain=-14); P(107.7, 'drip', gain=-15)      # wet ink
P(111.8, 'stinger-evil', 0, 6.0, -8, fo=2.0)                # "اسمك"
P(114.8, 'boom-low', gain=-11, fo=1.0)                      # "وتاريخ الليلة"
P(118.0, 'boom-deep', 0, 5.0, -8, fo=1.5)                   # lamp dies
P(122.0, 'whispers', 10.0, 4.0, -15, 0.5, 1.0)              # breath behind the neck
P(125.4, 'whispers', 0, 7.2, -9, 0.3, 0.5)                 # "وصوت…"
P(132.6, 'whispers', 7.0, 7.0, -11, 0.3, 1.5)               # the voice
P(137.85, 'stinger-evil', 0, 6.0, -7, fo=2.0)               # "سجّلناك"
P(139.6, 'heartbeat', 20.0, 8.5, -14, 1.0, 1.5)             # the choice
P(142.3, 'fire', 10.0, 3.0, -18, 0.3, 1.0)                  # "تحرق"
P(147.3, 'stinger-bell', 0, 4.5, -10, fo=1.5)               # "شكون وراك؟"
SFX_TRIM, SFX_DUCK = -6, -8  # whole bus 6 dB lower; a further 8 dB down while the voice speaks
bus = sfx * db(SFX_TRIM) * (1 - duck * (1 - db(SFX_DUCK)))
# rider: 10 ms hops, 120 ms RMS; where the voice is active, cap effects at voice -8 dB (fast attack, 300 ms release)
hop2 = 480; k = np.ones(5760) / 5760
rms = lambda x: np.sqrt(np.convolve((x ** 2).mean(1), k, 'same')[::hop2])
vr = rms(np.pad(vo[:N], ((0, max(0, N - len(vo))), (0, 0)))); br = rms(bus)
want = np.where(vr > db(-42), np.minimum(1, vr * db(-8) / (br + 1e-9)), 1.0)
want = np.minimum(want, np.minimum(np.roll(want, 6), np.roll(want, -6)))  # look-ahead/behind 60 ms
gs = np.empty_like(want); s_ = 1.0
for i, v in enumerate(want): s_ = v if v < s_ else s_ + (v - s_) * 0.033; gs[i] = s_
bus *= np.interp(np.arange(N), np.arange(len(gs)) * hop2, gs)[:, None].astype(np.float32)
mix += bus
# check: wherever the voice is speaking, effects must stay >= 6 dB under it (400 ms windows, 200 ms hop)
w = int(0.4 * SR); bad = []
for i in range(0, min(N, len(vo)) - w, w // 2):
    v = np.sqrt((vo[i:i+w] ** 2).mean()); b = np.sqrt((bus[i:i+w] ** 2).mean())
    if v > db(-40) and b > v * db(-6): bad.append((round(20 * np.log10(b / v) + 6, 1), round(i / SR, 1)))
bad.sort(reverse=True); print('windows over target:', len(bad), 'worst (dB over, time):', bad[:12])
sf.write('cache/mix/al-kitab-mix-v3-pre.wav', mix, SR, subtype='FLOAT')
print('VO', round(vo_l, 1), 'LUFS · mix', round(meter.integrated_loudness(mix), 1), 'LUFS · peak', round(20 * np.log10(np.abs(mix).max()), 1), 'dBFS')
