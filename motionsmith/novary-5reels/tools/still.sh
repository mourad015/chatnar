#!/bin/bash
# still.sh project out t1 t2 ... : one frame each at 0.45 scale, tiled 4 wide
P=/home/user/chatnar/motionsmith/$1; O=$2; shift 2; cd $P; D=cache/st_$$; mkdir -p $D; i=0
for t in "$@"; do ( node src/render.js --from $t --to $(python3 -c "print($t+0.034)") --fps 30 --scale 0.45 --out $D --name f$(printf %02d $i) >/dev/null 2>&1; ffmpeg -nostdin -v error -y -i $D/f$(printf %02d $i).mp4 -frames:v 1 $D/f$(printf %02d $i).png ) & i=$((i+1)); [ $((i%4)) = 0 ] && wait; done; wait
ffmpeg -nostdin -v error -y -framerate 1 -i $D/f%02d.png -vf "tile=4x$(( (i+3)/4 )):padding=6" -frames:v 1 -q:v 3 $O; rm -r $D; ls -la $O
