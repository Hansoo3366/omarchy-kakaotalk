# LAB is a scratch folder holding its own HOME and Wine prefix; the real KakaoTalk is never used.
export H="${LAB:?set LAB to an empty scratch folder}"; export S="$(dirname "$H")"
RUNNERS="${XDG_DATA_HOME:-$HOME/.local/share}/omarchy-kakaotalk/runners"
export WB="$(find "$RUNNERS" -maxdepth 2 -name bin | sort -V | tail -n1)"
export HOME="$H/home" XDG_RUNTIME_DIR="/run/user/$UID/ktlab"
unset HYPRLAND_INSTANCE_SIGNATURE WAYLAND_DISPLAY DISPLAY XDG_CONFIG_HOME XDG_DATA_HOME XDG_STATE_HOME HYPRLAND_CMD
export DBUS_SESSION_BUS_ADDRESS=disabled: LIBSEAT_BACKEND=seatd SEATD_SOCK=/nonexistent XMODIFIERS=
export WINEPREFIX="$H/prefix" WINEDEBUG=-all WINEDLLOVERRIDES="winebth.sys=;winebus.sys=;winehid.sys=;wineusb.sys=;tabtip.exe=;winemenubuilder=;mscoree=d;mshtml=d"
