# Align the script to the VO from Whisper transcripts of short pause-separated spans (cache/asr_fine.json).
import re, json, numpy as np
old = json.load(open('plan/beats.json', encoding='utf8'))
asr = json.load(open('cache/asr_fine.json', encoding='utf8'))
DIA = re.compile(r'[ً-ْٰـ]')
def norm(s):
    s = DIA.sub('', s)
    s = re.sub('[أإآٱ]', 'ا', s).replace('ة', 'ه').replace('ى', 'ي').replace('ؤ', 'و').replace('ئ', 'ي')
    s = s.replace('100', 'مية')
    return re.sub(r'[^ء-ي]', '', s)
# script chars → (word index)
words = []; lid = []
for l in old['lines']:
    for w in l['text'].split():
        words.append(w); lid.append(l['id'])
S = []; Sw = []
for i, w in enumerate(words):
    for c in norm(w): S.append(c); Sw.append(i)
# asr chars → time (spread evenly over its span)
A = []; At = []
for ch in asr['chunks']:
    n = norm(ch['text']); 
    if not n: continue
    d = ch['end'] - ch['start']
    for j, c in enumerate(n): A.append(c); At.append(ch['start'] + d * (j + 0.5) / len(n))
n, m = len(S), len(A); print('script chars', n, 'asr chars', m)
# Needleman–Wunsch (match +2, mismatch -1, gap -1), row by row in numpy
GAP = -1.0
sc = np.zeros((n + 1, m + 1), np.float32); tb = np.zeros((n + 1, m + 1), np.uint8)
sc[0, :] = GAP * np.arange(m + 1); sc[:, 0] = GAP * np.arange(n + 1); tb[0, 1:] = 2; tb[1:, 0] = 1
Aarr = np.array([ord(c) for c in A])
for i in range(1, n + 1):
    match = np.where(Aarr == ord(S[i - 1]), 2.0, -1.0)
    diag = sc[i - 1, :-1] + match; up = sc[i - 1, 1:] + GAP
    best = np.maximum(diag, up); src = np.where(diag >= up, 0, 1).astype(np.uint8)
    row = np.empty(m + 1, np.float32); row[0] = sc[i, 0]; tr = np.empty(m + 1, np.uint8); tr[0] = 1
    for j in range(1, m + 1):  # left gaps need a scan
        l = row[j - 1] + GAP
        if l > best[j - 1]: row[j] = l; tr[j] = 2
        else: row[j] = best[j - 1]; tr[j] = src[j - 1]
    sc[i] = row; tb[i] = tr
i, j = n, m; pairs = []
while i > 0 or j > 0:
    t = tb[i, j]
    if t == 0: pairs.append((i - 1, j - 1)); i -= 1; j -= 1
    elif t == 1: i -= 1
    else: j -= 1
wt = {}
for si, aj in pairs:
    if S[si] == A[aj]: wt.setdefault(Sw[si], []).append(At[aj])
# word times; fill gaps by interpolation
ws = [None] * len(words)
for i in range(len(words)):
    if i in wt and len(wt[i]): ws[i] = [min(wt[i]), max(wt[i])]
known = [i for i in range(len(words)) if ws[i]]
for i in range(len(words)):
    if ws[i] is None:
        p = max([k for k in known if k < i], default=None); q = min([k for k in known if k > i], default=None)
        a = ws[p][1] if p is not None else 0.3; b = ws[q][0] if q is not None else old['duration']
        ws[i] = [a, b]; print('interp', words[i])
# snap: speech onsets/offsets from spans
spans = asr['spans']; starts = [s for s, e in spans]; ends = [e for s, e in spans]
def snap(x, arr, tol): c = min(arr, key=lambda v: abs(v - x)); return c if abs(c - x) <= tol else x
avgc = 0.075  # half a char spread
out = []; wi = 0
for l in old['lines']:
    k = len(l['text'].split()); idx = list(range(wi, wi + k)); wi += k
    st = snap(ws[idx[0]][0] - avgc, starts, 0.45); en = snap(ws[idx[-1]][1] + avgc, ends, 0.45)
    wl = [{'w': words[i], 's': round(ws[i][0] - avgc, 2), 'e': round(ws[i][1] + avgc, 2)} for i in idx]
    wl[0]['s'] = round(st, 2); wl[-1]['e'] = round(en, 2)
    out.append({'id': l['id'], 'start': round(st, 2), 'end': round(en, 2), 'text': l['text'], 'words': wl})
for a, b in zip(out, out[1:]):  # keep monotonic
    if b['start'] < a['end']: m_ = (a['end'] + b['start']) / 2; a['end'] = b['start'] = round(m_, 2)
for o, l in zip(out, old['lines']):
    print(f"{o['id']} {o['start']:7.2f}-{o['end']:7.2f}  old {l['start']:7.2f} Δ{o['start']-l['start']:+6.2f}  {o['text'][:45]}")
json.dump({'source': old['source'], 'duration': old['duration'],
           'timing': 'Aligned: Whisper turbo transcripts of pause-separated spans, matched to the script character by character; line edges snapped to speech onsets/offsets',
           'lines': out}, open('plan/beats.json', 'w', encoding='utf8'), ensure_ascii=False, indent=1)
