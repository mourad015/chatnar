#!/bin/bash
# full.sh project name duration ver : 4 parallel frame-aligned segments, 1080p + 720p
P=/home/user/chatnar/motionsmith/$1; name=$2; D=$3; V=$4; cd $P; rm -rf cache/seg; mkdir -p cache/seg renders/final
N=$(python3 -c "import math;print(math.floor($D*30))"); Q=$(( (N+3)/4 ))
for i in 0 1 2 3; do a=$(python3 -c "print($i*$Q/30)"); b=$(python3 -c "print(min($N,($i+1)*$Q)/30)"); node src/render.js --from $a --to $b --fps 30 --scale 1 --out cache/seg --name seg$i > cache/seg/log$i.txt 2>&1 & done; wait
for i in 0 1 2 3; do echo "file 'seg$i.mp4'"; done > cache/seg/list.txt
O="renders/final/$name $V"; ffmpeg -nostdin -loglevel error -y -f concat -safe 0 -i cache/seg/list.txt -i renders/audio/mix.wav -map 0:v -map 1:a -vf "scale=in_color_matrix=bt601:out_color_matrix=bt709:out_range=tv,setparams=colorspace=bt709:color_primaries=bt709:color_trc=bt709:range=tv" -colorspace bt709 -color_primaries bt709 -color_trc bt709 -color_range tv -c:v libx264 -crf 19 -preset medium -pix_fmt yuv420p -c:a aac -b:a 256k -ar 44100 -shortest -movflags +faststart "$O - 1080p.mp4"
ffmpeg -nostdin -loglevel error -y -i "$O - 1080p.mp4" -vf scale=720:1280:flags=lanczos -colorspace bt709 -color_primaries bt709 -color_trc bt709 -color_range tv -c:v libx264 -crf 21 -preset medium -c:a copy -movflags +faststart "$O - 720p.mp4"
echo "expected frames $N"; for f in "$O - 1080p.mp4" "$O - 720p.mp4"; do ffprobe -v error -count_packets -show_entries stream=codec_name,width,height,nb_read_packets,sample_rate,duration -of csv=p=0 "$f"; ls -la "$f"; done
