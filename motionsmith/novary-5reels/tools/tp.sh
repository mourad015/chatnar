#!/bin/bash
# tp.sh project : lower the loudest peaks of the finished mix so the AAC file stays under -1 dBTP
cd /home/user/chatnar/motionsmith/$1/renders/audio; ffmpeg -nostdin -v error -y -i mix.wav -af "aresample=192000,alimiter=limit=0.72:attack=2:release=50:level=disabled,aresample=48000" -c:a pcm_s16le mix_tp.wav && mv mix_tp.wav mix.wav
ffmpeg -nostdin -v error -y -i mix.wav -c:a aac -b:a 256k -ar 44100 t_$$.m4a; echo "$1 $(ffmpeg -nostdin -nostats -i t_$$.m4a -af ebur128=peak=true -f null - 2>&1 | grep -E ' I:| Peak:' | tail -2 | tr -s ' ' | tr '\n' ' ')"; rm t_$$.m4a
