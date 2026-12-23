#!/bin/bash
# brxconv.sh - convert DXF <-> DWG headless with a local BRX host
# usage: brxconv.sh [-r VER] [-t SECS] [-k] input.{dxf,dwg} [output.{dwg,dxf}]
#   -r VER    target version: 2000 2004 2007 2010 2013 2018 (default 2018)
#   -t SECS   timeout (default 150)
#   -k        keep the work dir with the log
# Without output: the input basename with the other extension, in the cwd.
# The log goes to <output>.brx.log. Exits 0 if the output was written.
B=${BRX:-/opt/bricsys/bricscad/v27}
BRXHOME=${BRXHOME:-/var/tmp/brxhome} # the licensed profile, with PROXYNOTICE 0
ver=2018; tmo=150; keep=
while getopts r:t:k o; do
    case $o in
    r) ver=$OPTARG ;;
    t) tmo=$OPTARG ;;
    k) keep=1 ;;
    *) sed -n '2,8p' "$0"; exit 2 ;;
    esac
done
shift $((OPTIND - 1))
[ -f "$1" ] || { sed -n '2,8p' "$0"; exit 2; }
in=$(realpath "$1")
base=$(basename "$1"); ext=${base##*.}; base=${base%.*}
case ${ext,,} in
dxf) oext=dwg ;;
dwg | dwt) oext=dxf ;;
*) echo "brxconv: unknown input type .$ext" >&2; exit 2 ;;
esac
out=$(realpath -m "${2:-$base.$oext}")
oext=${out##*.}
# acSaveAsType: acNNNN_dwg, +1 for acNNNN_dxf
case $ver in
2000) typ=12 ;; 2004) typ=24 ;; 2007) typ=36 ;;
2010) typ=48 ;; 2013) typ=60 ;; 2018) typ=64 ;;
*) echo "brxconv: unknown version $ver" >&2; exit 2 ;;
esac
[ "${oext,,}" = dxf ] && typ=$((typ + 1))
[ "$in" = "$out" ] && { echo "brxconv: output is the input" >&2; exit 2; }

W=$(mktemp -d /var/tmp/brxconv.XXXXXX)
# a copy: no lock files beside the input
cp "$in" "$W/in.${ext,,}"
cat > "$W/save.lsp" <<EOF
(vl-load-com)
(setvar "FILEDIA" 0) (setvar "CMDDIA" 0) (setvar "EXPERT" 5)
(setq r (vl-catch-all-apply 'vla-saveas
  (list (vla-get-activedocument (vlax-get-acad-object)) "$W/out.$oext" $typ)))
(setq f (open "$W/lisp.log" "w"))
(write-line (if (vl-catch-all-error-p r)
              (strcat "ERR " (vl-catch-all-error-message r)) "ok") f)
(close f)
EOF
printf '(load "%s")\n_.QUIT\n_N\n' "$W/save.lsp" > "$W/conv.scr"
rm -f "$out"
# it may hang at quit, after the save: the output decides.
# one at a time: parallel runs corrupt the profile
flock -o "$BRXHOME/.brxconv.lock" timeout -k 5 "$tmo" \
    xvfb-run -s "-screen 0 1400x1000x24 +extension GLX" -a \
    env -u WAYLAND_DISPLAY HOME="$BRXHOME" \
    "$B/bricscad.sh" "$W/in.${ext,,}" -nologo -b "$W/conv.scr" > "$W/brx.log" 2>&1
rc=$?
pkill -9 -f "$W/in.${ext,,}" 2> /dev/null
{ cat "$W/lisp.log" 2> /dev/null; grep -vE 'Gtk-|^$' "$W/brx.log"; } > "$out.brx.log"
if [ -s "$W/out.$oext" ]; then
    mv "$W/out.$oext" "$out"; rc=0
else
    echo "brxconv: no output for $1 (rc=$rc), see $out.brx.log" >&2
    [ $rc = 0 ] && rc=1
fi
if [ -n "$keep" ]; then
    echo "work dir: $W" >&2
else
    rm -rf "$W"
fi
exit $rc
