#!/bin/bash
# voice.sh <project> <file in novary-5reels/vo> : words, tightened silences, timings (review the unmatched words by hand afterwards)
S=/tmp/claude-0/s/585078779070/scratchpad; M=/home/user/chatnar/motionsmith; P=$M/$1; mkdir -p $P/assets/vo $P/cache; cd $P
ffmpeg -nostdin -v error -y -i $M/novary-5reels/vo/$2 -ar 44100 -ac 1 assets/vo/vo_raw.wav; ffmpeg -nostdin -hide_banner -i assets/vo/vo_raw.wav -af ebur128 -f null - 2>&1 | grep -E "Duration|I:" | tail -2
~/.framewright/venv/bin/python -I $S/tr.py assets/vo/vo_raw.wav medium cache/words_raw.json
python3 $S/tighten.py assets/vo/vo_raw.wav cache/words_raw.json assets/vo/vo_t.wav 0.45 1.0; cp -n src/beats.js cache/beats_fake.js
D=$(ffprobe -v error -show_entries format=duration -of csv=p=0 assets/vo/vo_t.wav); python3 $S/align.py $D x > cache/al.txt; cat cache/al.txt; python3 $S/snap.py
python3 -c "import json;print(' '.join(w['w'] for w in json.load(open('cache/whisper_words.json'))))"
