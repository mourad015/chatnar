#!/bin/bash
# reel 2 v7: quarter 2 (frames 817-1633) again in two halves, the other quarters from v6
S=/tmp/claude-0/s/585078779070/scratchpad; cd /home/user/chatnar/motionsmith/tunisia-horror-ep20-taxi; mkdir -p cache/part; rm -f cache/part/p*.mp4
r(){ node src/render.js --from $(python3 -c "print($2/30)") --to $(python3 -c "print($3/30)") --fps 30 --scale 1 --out cache/part --name $1 > cache/part/$1.txt 2>&1; }
r p0 817 1226 & r p1 1226 1634 & wait
{ echo "file '$S/v6seg/seg0.mp4'"; echo "file '$PWD/cache/part/p0.mp4'"; echo "file '$PWD/cache/part/p1.mp4'"; echo "file '$S/v6seg/seg2.mp4'"; echo "file '$S/v6seg/seg3.mp4'"; } > cache/part/list.txt
for f in cache/part/p0.mp4 cache/part/p1.mp4; do ffprobe -v error -count_packets -show_entries stream=nb_read_packets -of csv=p=0 $f; done
O="renders/final/التاكسي بلاش ج1 v7"
ffmpeg -nostdin -loglevel error -y -f concat -safe 0 -i cache/part/list.txt -i renders/audio/mix.wav -map 0:v -map 1:a -vf "scale=in_color_matrix=bt601:out_color_matrix=bt709:out_range=tv,setparams=colorspace=bt709:color_primaries=bt709:color_trc=bt709:range=tv" -colorspace bt709 -color_primaries bt709 -color_trc bt709 -color_range tv -c:v libx264 -crf 19 -preset medium -pix_fmt yuv420p -c:a aac -b:a 256k -ar 44100 -shortest -movflags +faststart "$O - 1080p.mp4"
ffmpeg -nostdin -loglevel error -y -i "$O - 1080p.mp4" -vf scale=720:1280:flags=lanczos -colorspace bt709 -color_primaries bt709 -color_trc bt709 -color_range tv -c:v libx264 -crf 21 -preset medium -c:a copy -movflags +faststart "$O - 720p.mp4"
echo "expected frames 3265"; for f in "$O - 1080p.mp4" "$O - 720p.mp4"; do ffprobe -v error -count_packets -show_entries stream=codec_name,width,height,nb_read_packets,sample_rate,duration -of csv=p=0 "$f"; ls -la "$f"; done
