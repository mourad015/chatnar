#!/bin/bash
# build.sh <project> : head + body.js + tail -> src/film_new.js, then the shot list check
S=/tmp/claude-0/s/585078779070/scratchpad; P=/home/user/chatnar/motionsmith/$1; cat $S/tl/head.js $P/plan/body.js $S/tl/tail.js > $P/src/film_new.js
printf "import { film } from '../film_new.js';\nexport const draw = (ctx, t, i) => film(ctx, t, i);\n" > $P/src/scenes/film.js
D=$(node -e "import('$P/src/film_new.js').then(m=>console.log(m.DURATION.toFixed(2)))") || exit 1
sed -i "s/DURATION = [0-9.]*/DURATION = $D/" $P/src/data.js; node $S/shots19.mjs $P film_new 2.9
