#!/bin/bash
# mix.sh project : music under the voice, effects under the voice, peaks
PHONE=1 python3 /tmp/claude-0/s/585078779070/scratchpad/gains.py $1 | sed -n '3,4p' && python3 /tmp/claude-0/s/585078779070/scratchpad/sfx_level.py $1 && bash /tmp/claude-0/s/585078779070/scratchpad/tp.sh $1
