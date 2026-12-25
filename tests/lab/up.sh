. "$(dirname "$0")/env.sh"; mkdir -p -m700 $XDG_RUNTIME_DIR
printf 'output HEADLESS-1 resolution 1920x1080\ndefault_border none\nxwayland disable\n' > $H/sway.conf
WLR_BACKENDS=headless WLR_LIBINPUT_NO_DEVICES=1 setsid -f sway --unsupported-gpu -c $H/sway.conf >$H/sway.log 2>&1; sleep 3
W=$(ls $XDG_RUNTIME_DIR | grep -E '^wayland-[0-9]+$' | head -1); echo "sway: $W"
WAYLAND_DISPLAY=$W LD_PRELOAD=$H/shim.so HYPRLAND_NO_CRASHREPORTER=1 setsid -f Hyprland -c $H/home/.config/hypr/hyprland.lua >$H/hl.log 2>&1; sleep 6
SIG=$(ls $XDG_RUNTIME_DIR/hypr | tail -1); echo "export HYPRLAND_INSTANCE_SIGNATURE=$SIG WAYLAND_DISPLAY=$(ls $XDG_RUNTIME_DIR | grep -E '^wayland-[0-9]+$' | grep -v "^$W$" | head -1)" > $H/inst.sh; cat $H/inst.sh
. $H/inst.sh; hyprctl monitors -j | jq -c '.[]|[.name,.width,.height,.scale]'; hyprctl configerrors
