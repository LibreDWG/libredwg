#!/bin/bash
# acadconv.sh - convert DXF <-> DWG headless with accoreconsole. UNTESTED
# usage: acadconv.sh [-r VER] [-t SECS] [-k] input.{dxf,dwg} [output.{dwg,dxf}]
#   -r VER    target version: 2000 2004 2007 2010 2013 2018 (default 2018)
#   -t SECS   timeout (default 150)
#   -k        keep the work dir with the log
# Without output: the input basename with the other extension, in the cwd.
# The log goes to <output>.acad.log. Exits 0 if the output was written.
# ACCORE is the path of accoreconsole.exe, ACCORE_RUN an optional launcher
# (e.g. wine). Runs under cygwin, msys, WSL or wine.
ACCORE=${ACCORE:-C:/Program Files/Autodesk/AutoCAD 2024/accoreconsole.exe}
ver=2018; tmo=150; keep=
while getopts r:t:k o; do
    case $o in
    r) ver=$OPTARG ;;
    t) tmo=$OPTARG ;;
    k) keep=1 ;;
    *) sed -n '2,10p' "$0"; exit 2 ;;
    esac
done
shift $((OPTIND - 1))
[ -f "$1" ] || { sed -n '2,10p' "$0"; exit 2; }
in=$(realpath "$1")
base=$(basename "$1"); ext=${base##*.}; base=${base%.*}
case ${ext,,} in
dxf) oext=dwg ;;
dwg | dwt) oext=dxf ;;
*) echo "acadconv: unknown input type .$ext" >&2; exit 2 ;;
esac
out=$(realpath -m "${2:-$base.$oext}")
oext=${out##*.}
case $ver in
2000 | 2004 | 2007 | 2010 | 2013 | 2018) ;;
*) echo "acadconv: unknown version $ver" >&2; exit 2 ;;
esac
[ "$in" = "$out" ] && { echo "acadconv: output is the input" >&2; exit 2; }

# the windows path of a native path, with forward slashes
winpath () {
    if command -v cygpath > /dev/null; then cygpath -m "$1"
    elif command -v wslpath > /dev/null; then wslpath -m "$1"
    elif command -v winepath > /dev/null; then winepath -w "$1" | tr "\\\\" /
    else echo "$1"
    fi
}

W=$(mktemp -d "${TMPDIR:-/tmp}/acadconv.XXXXXX")
# a copy: no lock files beside the input
cp "$in" "$W/in.${ext,,}"
wout=$(winpath "$W")/out.$oext
{
    echo '_.FILEDIA 0'
    echo '_.CMDDIA 0'
    echo '_.EXPERT 5'
    if [ "${oext,,}" = dxf ]; then
        # format, then the accuracy prompt with its Version option
        echo "_.SAVEAS _DXF _V $ver 16 \"$wout\""
    else
        echo "_.SAVEAS $ver \"$wout\""
    fi
    echo '_.QUIT _Y'
} > "$W/conv.scr"
rm -f "$out"
# shellcheck disable=SC2086
timeout -k 5 "$tmo" $ACCORE_RUN "$ACCORE" /i "$(winpath "$W/in.${ext,,}")" \
    /s "$(winpath "$W/conv.scr")" /l en-US > "$W/acad.log" 2>&1
rc=$?
# the console log is UTF-16
tr -d '\000\r' < "$W/acad.log" > "$out.acad.log"
if [ -s "$W/out.$oext" ]; then
    mv "$W/out.$oext" "$out"; rc=0
else
    echo "acadconv: no output for $1 (rc=$rc), see $out.acad.log" >&2
    [ $rc = 0 ] && rc=1
fi
if [ -n "$keep" ]; then
    echo "work dir: $W" >&2
else
    rm -rf "$W"
fi
exit $rc
