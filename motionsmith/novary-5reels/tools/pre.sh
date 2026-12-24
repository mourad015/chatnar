#!/bin/bash
# pre.sh project : dense review sheets, 4 frames a second, 10 frames a sheet (2.5 s per sheet) -> cache/pre/p_NNN.jpg
P=/home/user/chatnar/motionsmith/$1; cd $P; rm -rf cache/pre; mkdir -p cache/pre; D=$(node -e "import('$P/src/film_new.js').then(m=>console.log(m.DURATION.toFixed(2)))")
q=$(python3 -c "import math;print(math.ceil($D/4*4)/4)"); for i in 0 1 2 3; do a=$(python3 -c "print($i*$q)"); b=$(python3 -c "print(min($D,($i+1)*$q))"); node src/render.js --from $a --to $b --fps 4 --scale 0.4 --out cache/pre --name s$i > cache/pre/l$i.txt 2>&1 & done; wait
for i in 0 1 2 3; do echo "file 's$i.mp4'"; done > cache/pre/l.txt
ffmpeg -nostdin -v error -y -f concat -safe 0 -i cache/pre/l.txt -vf "tile=5x2:padding=6" -q:v 3 -start_number 0 cache/pre/p_%03d.jpg; echo "duration $D, sheets $(ls cache/pre/*.jpg | wc -l) (sheet n shows seconds n*2.5 to n*2.5+2.25)"
