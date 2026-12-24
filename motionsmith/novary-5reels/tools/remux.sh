#!/bin/bash
# remux.sh project "name" ver : put the current mix.wav under the finished pictures (video copied, not re-encoded)
cd /home/user/chatnar/motionsmith/$1/renders/final
for q in 1080p 720p; do f="$2 $3 - $q.mp4"; ffmpeg -nostdin -v error -y -i "$f" -i ../audio/mix.wav -map 0:v -map 1:a -c:v copy -c:a aac -b:a 256k -ar 44100 -shortest -movflags +faststart t_$q.mp4 && mv t_$q.mp4 "$f"
echo "$f $(ffprobe -v error -show_entries stream=nb_frames,duration,sample_rate -of csv=p=0 "$f" | tr '\n' ' ') $(ffmpeg -nostdin -nostats -i "$f" -vn -af ebur128=peak=true -f null - 2>&1 | grep -E ' I:| Peak:' | tail -2 | tr -s ' ' | tr '\n' ' ')"; done
