#!/usr/bin/env bash
# Letterbox, titles, sound, H.264.
#   composite.sh <framesDir> <overlayDir> <audio.wav | -> <out.mp4>
# framesDir: f0000.ppm.. (24 fps, aspect 2.4; any size, scaled to 1920x800). overlayDir: output of titles.mjs (reads overlays.tsv). "-" = silent track.
# Optional environment: START=<s> END=<s> (film time, default 0 and 40) previews a range; PRESET (slow), CRF (15), THREADS (0 = all), HEIGHT (1080).
set -euo pipefail
[ $# -eq 4 ] || { sed -n 2,5p "$0" >&2; exit 2; }
FR=$1 OV=$2 WAV=$3 OUT=$4 START=${START:-0} END=${END:-40} FPS=24
F0=$(awk "BEGIN{printf \"%d\", $START*$FPS+.5}") F1=$(awk "BEGIN{printf \"%d\", $END*$FPS+.5}")   # frames F0 .. F1-1
N=$((F1 - F0)); [ $N -gt 0 ] || { echo "END must be after START" >&2; exit 2; }
[ -f "$OV/overlays.tsv" ] || { echo "no overlays.tsv in $OV: run titles.mjs first" >&2; exit 2; }
miss=0; for ((i = F0; i < F1; i++)); do printf -v f '%s/f%04d.ppm' "$FR" $i; [ -s "$f" ] || { [ $miss -lt 5 ] && echo "missing $f" >&2; miss=$((miss + 1)); }; done
[ $miss -eq 0 ] || { echo "$miss of $N frames missing" >&2; exit 1; }
S0=$(awk "BEGIN{print $F0/$FPS}") DUR=$(awk "BEGIN{print $N/$FPS}")

in=(-framerate $FPS -start_number $F0 -i "$FR/f%04d.ppm")
if [ "$WAV" = - ]; then in+=(-f lavfi -i "anullsrc=r=48000:cl=stereo"); else in+=(-ss "$S0" -i "$WAV"); fi
# everything is blended in RGB; the only conversion is the last one, to BT.709 limited range
g="[0:v]trim=end_frame=$N,scale=1920:800:flags=lanczos,setsar=1,format=gbrp,pad=1920:1080:0:140:black[v0]"
k=2 n=0
while IFS=$'\t' read -r name file t0 t1 fin fout; do
  a=$(awk "BEGIN{printf \"%d\", $t0*$FPS+.5}") b=$(awk "BEGIN{printf \"%d\", $t1*$FPS+.5}")
  { [ "$b" -gt $F0 ] && [ "$a" -lt $F1 ]; } || continue
  L=$((b - a)) skip=$((a < F0 ? F0 - a : 0)) at=$((a > F0 ? a - F0 : 0))
  case $file in *%0*) in+=(-framerate $FPS -start_number 0 -i "$OV/$file");; *) in+=(-loop 1 -framerate $FPS -i "$OV/$file");; esac
  # fades are counted on the cue's own clock, then the cue is cut to the preview range and moved into place
  g+=";[$k:v]format=gbrap,trim=end_frame=$L,fade=in:0:$fin:alpha=1,fade=out:$((L - fout)):$fout:alpha=1,trim=start_frame=$skip,setpts=PTS-STARTPTS+$at/$FPS/TB[o$n]"
  g+=";[v$n][o$n]overlay=format=gbrp:eof_action=pass:repeatlast=0[v$((n + 1))]"
  k=$((k + 1)) n=$((n + 1))
done < "$OV/overlays.tsv"
g+=";[v$n]scale=-2:${HEIGHT:-1080}:out_color_matrix=bt709:out_range=tv:flags=lanczos+accurate_rnd+full_chroma_int,format=yuv420p,setparams=range=tv:color_primaries=bt709:color_trc=bt709:colorspace=bt709[v]"
g+=";[1:a]aresample=48000,aformat=channel_layouts=stereo,apad[a]"
ffmpeg -hide_banner -loglevel error -y "${in[@]}" -filter_complex "$g" -map "[v]" -map "[a]" -t "$DUR" -r $FPS \
  -c:v libx264 -profile:v high -preset "${PRESET:-slow}" -crf "${CRF:-15}" -threads "${THREADS:-0}" -pix_fmt yuv420p -color_range tv -colorspace bt709 -color_primaries bt709 -color_trc bt709 \
  -c:a aac -b:a 256k -movflags +faststart "$OUT" </dev/null
echo "$OUT  $N frames from ${S0}s"
