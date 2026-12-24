#!/bin/bash
# phone.sh <project> "<name>" <ver> : 720p copy under 29 MB (2-pass, audio copied at 160k) for the phone
P=/home/user/chatnar/motionsmith/$1/renders/final; I="$P/$2 $3 - 1080p.mp4"; O="$P/$2 $3 - phone.mp4"; T=$(mktemp -d)
D=$(ffprobe -v error -show_entries format=duration -of csv=p=0 "$I"); B=$(python3 -c "print(min(4200,int(27.5*8000/$D-165)))")
C="-colorspace bt709 -color_primaries bt709 -color_trc bt709 -color_range tv"; V="-vf scale=720:1280:flags=lanczos $C -c:v libx264 -preset medium -b:v ${B}k -maxrate $((B*2))k -bufsize $((B*4))k -pix_fmt yuv420p -passlogfile $T/p"
ffmpeg -nostdin -v error -y -i "$I" $V -pass 1 -an -f null - && ffmpeg -nostdin -v error -y -i "$I" $V -pass 2 -c:a aac -b:a 160k -ar 44100 -movflags +faststart "$O"
rm -r "$T"; echo "$2 $3: ${B}k, $(stat -c %s "$O") bytes, $(ffprobe -v error -show_entries format=duration -of csv=p=0 "$O") s of $D"
