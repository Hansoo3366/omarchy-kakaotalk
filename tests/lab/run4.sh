. "$(dirname "$0")/env.sh"; . $H/inst.sh; export DISPLAY=:1
[ -d $WINEPREFIX/drive_c ] || { mkdir -p $WINEPREFIX; timeout 100 $WB/wine wineboot -i >/dev/null 2>&1; $WB/wineserver -w; }
exec python3 -I $(dirname "$(readlink -f "$0")")/t4.py "$@"
