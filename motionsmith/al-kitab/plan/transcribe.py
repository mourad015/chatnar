import re, json, subprocess, sys, numpy as np, soundfile as sf, sherpa_onnx, time
VO = sys.argv[1]; OUT = sys.argv[2]
M = '/root/.framewright/models/sherpa-onnx-whisper-turbo/'
out = subprocess.run(['ffmpeg','-hide_banner','-i',VO,'-af','silencedetect=noise=-36dB:d=0.15','-f','null','-'],capture_output=True,text=True).stderr
st=[float(x) for x in re.findall(r'silence_start: ([\d.]+)',out)]; en=[float(x) for x in re.findall(r'silence_end: ([\d.]+)',out)]
a, sr = sf.read(VO, dtype='float32')
if a.ndim > 1: a = a.mean(1)
if sr != 16000:
    import librosa; a = librosa.resample(a, orig_sr=sr, target_sr=16000); sr = 16000
dur = len(a)/sr
# speech spans between silences
spans=[]; prev=0.0
for s,e in zip(st,en):
    if s-prev>0.05: spans.append([prev,s])
    prev=e
if dur-prev>0.05: spans.append([prev,dur])
# merge into chunks of >=2.5s (cut only at pauses), max 20s
chunks=[]; cur=None
for s,e in spans:
    if cur is None: cur=[s,e]
    elif cur[1]-cur[0] < 0.7 and e-cur[0] < 6: cur[1]=e
    else: chunks.append(cur); cur=[s,e]
chunks.append(cur)
rec = sherpa_onnx.OfflineRecognizer.from_whisper(encoder=M+'turbo-encoder.int8.onnx', decoder=M+'turbo-decoder.int8.onnx', tokens=M+'turbo-tokens.txt', language='ar', task='transcribe', num_threads=4, enable_token_timestamps=True)
res=[]; t0=time.time()
for s,e in chunks:
    seg = a[int(max(0,s-0.08)*sr):int(min(dur,e+0.08)*sr)]
    stv = rec.create_stream(); stv.set_option('max_tokens_per_second','16'); stv.accept_waveform(sr, seg); rec.decode_stream(stv)
    txt = stv.result.text.strip(); off=max(0,s-0.08); r=stv.result; res.append({'start':round(s,3),'end':round(e,3),'text':txt,'ts':[round(off+x,3) for x in r.timestamps]})
    print(f'{s:7.2f}-{e:7.2f} {txt}', flush=True)
json.dump({'spans':spans,'chunks':res}, open(OUT,'w',encoding='utf8'), ensure_ascii=False, indent=1)
print('done', round(time.time()-t0,1), 's', file=sys.stderr)
