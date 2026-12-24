#!/bin/bash
# scan.sh project duration : 4 parallel low-res segments at 2 fps -> contact sheets cache/scan/sheet_*.jpg (each cell 0.5 s, 40 per sheet)
P=/home/user/chatnar/motionsmith/$1; cd $P; rm -rf cache/scan; mkdir -p cache/scan; D=$2
q=$(python3 -c "import math;print(math.ceil($D/4*2)/2)"); for i in 0 1 2 3; do a=$(python3 -c "print($i*$q)"); b=$(python3 -c "print(min($D,($i+1)*$q))"); node src/render.js --from $a --to $b --fps 2 --scale 0.3 --out cache/scan --name s$i > cache/scan/l$i.txt 2>&1 & done; wait
for i in 0 1 2 3; do echo "file 's$i.mp4'"; done > cache/scan/l.txt
ffmpeg -nostdin -v error -y -f concat -safe 0 -i cache/scan/l.txt -vf "scale=216:-1,tile=10x4:padding=4" -q:v 4 cache/scan/sheet_%02d.jpg; ls cache/scan/*.jpg; tail -2 cache/scan/l0.txt
