#!/bin/bash
# MIT License - see LICENSE
#
# Draws the weather icons and the symbols of the interface as PNG files in icons/, which ntqmltocpp bakes into the
# program. The files are in the repository; run this again only after changing a drawing. Needs rsvg-convert.
#   icons/make-icons.sh
set -euo pipefail
cd "$(dirname "$0")"

SUN='#FFC83D' MOON='#FFE9A8' DROP='#58B4F5' BOLT='#FFC83D' SNOW='#BFE3FA'
cloud() { # <fill> [transform]
    echo "<path transform='${2:-}' fill='$1' d='M28 76a17 17 0 0 1-2-33.9A24 24 0 0 1 72 37a19.5 19.5 0 0 1 2 39z'/>"
}
sun() { # <cx> <cy> <r> [angles of the rays]
    local out="<circle cx='$1' cy='$2' r='$3' fill='$SUN'/>"
    for a in ${4:-0 45 90 135 180 225 270 315}; do
        out+="<rect transform='rotate($a $1 $2)' x='$(($1 - 3))' y='$(($2 - $3 - 16))' width='6' height='10' rx='3' fill='$SUN'/>"
    done
    echo "$out"
}
moon() { echo "<path transform='$1' fill='$MOON' d='M58 16a36 36 0 1 0 28 50A31 31 0 0 1 58 16z'/>"; }
drops() { # <x of each>, every second one lower
    local out="" dy=0
    for x in "$@"; do
        out+="<path d='M$x $((74 + dy))l-5 13' stroke='$DROP' stroke-width='6' stroke-linecap='round'/>"
        dy=$((6 - dy))
    done
    echo "$out"
}
draw() { # <name> <body>
    echo "<svg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 100 100'>$2</svg>" | rsvg-convert -w "$size" -h "$size" -o "$1-$size.png"
}
up='translate(0 -12)'
for size in 240 52; do
    # White clouds on the colored header, grey-blue ones on the light sheet.
    if [ $size = 240 ]; then C='#FFFFFF' B='#D3DEE9'; else C='#A7B7C7' B='#C9D4DF'; fi
    draw clear-day "$(sun 50 50 22)"
    draw clear-night "$(moon '')"
    draw partly-day "$(sun 64 36 16 '315 0 45 90')$(cloud "$C" 'translate(-4 8)')"
    draw partly-night "$(moon 'translate(34 -4) scale(.62)')$(cloud "$C" 'translate(-4 8)')"
    draw cloudy "$(cloud "$B" 'translate(26 0) scale(.78)')$(cloud "$C" 'translate(-2 10)')"
    draw fog "$(cloud "$C" "$up")<path d='M20 76h60M30 89h44' stroke='$B' stroke-width='6' stroke-linecap='round'/>"
    draw drizzle "$(cloud "$C" "$up")$(drops 34 53 72)"
    draw rain "$(cloud "$C" "$up")$(drops 25 39 53 67 81)"
    draw snow "$(cloud "$C" "$up")<g fill='$SNOW'><circle cx='32' cy='78' r='5'/><circle cx='50' cy='86' r='5'/><circle cx='68' cy='78' r='5'/></g>"
    draw storm "$(cloud "$C" "$up")<path fill='$BOLT' d='M53 56L36 80h12l-5 18 21-26H51l8-16z'/>"
done
# Symbols, white so that ColorizedImage can tint them.
size=40
line="fill='none' stroke='#fff' stroke-width='9' stroke-linecap='round' stroke-linejoin='round'"
draw pin "<path fill='#fff' fill-rule='evenodd' d='M50 6a32 32 0 0 0-32 32c0 24 32 56 32 56s32-32 32-56A32 32 0 0 0 50 6zm0 20a12 12 0 1 1 0 24 12 12 0 0 1 0-24z'/>"
draw close "<path $line d='M22 22l56 56M78 22L22 78'/>"
draw search "<g $line><circle cx='43' cy='43' r='27'/><path d='M63 63l23 23'/></g>"
draw erase "<path $line d='M34 20h54v60H34L10 50zM48 38l24 24M72 38L48 62'/>"
draw check "<path $line d='M16 52l22 22 46-48'/>"
