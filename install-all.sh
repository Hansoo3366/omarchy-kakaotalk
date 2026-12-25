#!/usr/bin/env bash
# Installs KakaoTalk and every feature of this repository on Omarchy with one command:
#   bash <(curl -fsSL https://raw.githubusercontent.com/Hansoo3366/omarchy-kakaotalk/main/install-all.sh)
# Safe to run again: it updates what it installed and leaves the KakaoTalk login alone.
set -euo pipefail

REPO=https://github.com/Hansoo3366/omarchy-kakaotalk
PAYLOAD_URL="$REPO/releases/download/prebuilt-1/omarchy-kakaotalk-prebuilt.tar.xz"
PAYLOAD_SHA256=d2cee56f16ef146638e703db4c61552ccece460977aa62eabd8beec14da78246
# The prebuilt Wine files fit this version only.
RUNNER=soda-11.0-10

COUNT=1 DOCK=1 BAR=1 AUTOSTART=1
usage() {
  cat <<'T'
사용법: install-all.sh [옵션]
  --no-count       안 읽은 메시지 수를 읽지 않음
  --no-bar         상단바 아이콘을 넣지 않음
  --no-dock        독 배지를 넣지 않음
  --no-autostart   로그인할 때 자동으로 시작하지 않음
T
}
for arg in "$@"; do
  case "$arg" in
    --no-count) COUNT=0 ;; --no-bar) BAR=0 ;; --no-dock) DOCK=0 ;; --no-autostart) AUTOSTART=0 ;;
    -h|--help) usage; exit 0 ;;
    *) usage >&2; exit 2 ;;
  esac
done

skipped=()
step() { printf '\n\e[1m==> %s\e[0m\n' "$*"; }
skip() { echo "건너뜀: $*" >&2; skipped+=("$*"); }
die() { echo "오류: $*" >&2; exit 1; }

((EUID)) || die "root가 아니라 평소 쓰는 계정으로 실행하세요."
command -v pacman >/dev/null || die "Arch 계열(Omarchy)에서만 쓸 수 있어요."
config="$HOME/.config/hypr/hyprland.lua"
[[ -d /usr/share/omarchy && -e "$config" ]] || die "Omarchy(Hyprland Lua 설정)가 필요해요. 다른 환경은 README의 '빠른 설치'를 보세요."
data="$HOME/.local/share/omarchy-kakaotalk"
running() { pgrep -u "$UID" -f 'KakaoTalk\.exe' >/dev/null; }

step "필요한 패키지"
packages=(git curl python tar xz jq patch libnotify wl-clipboard imagemagick icoextract fcitx5-hangul
  noto-fonts-cjk noto-fonts-emoji lib32-mesa lib32-gnutls lib32-libpulse lib32-alsa-lib lib32-fontconfig
  lib32-libglvnd lib32-libxi lib32-libxinerama lib32-libxfixes lib32-libxcursor lib32-libxrandr lib32-libxcomposite)
mapfile -t missing < <(pacman -T "${packages[@]}" || true)
if ((${#missing[@]})); then
  echo "설치할 것: ${missing[*]}"
  if [[ -t 0 ]]; then sudo pacman -S --needed "${missing[@]}"
  else pkexec pacman -S --needed --noconfirm "${missing[@]}"; fi || die "패키지를 설치하지 못했어요. 'omarchy update'로 시스템을 업데이트한 뒤 다시 실행하세요."
else echo "모두 있어요."; fi

here="$(cd "$(dirname "${BASH_SOURCE[0]}")" 2>/dev/null && pwd || true)"
if [[ ! -f "$here/install.sh" || ! -d "$here/extras/omarchy" ]]; then
  step "파일 받기"
  here="$data/source"
  if [[ -d "$here/.git" ]]; then git -C "$here" pull -q --ff-only || die "$here 를 업데이트하지 못했어요."
  else git clone -q --depth 1 "$REPO.git" "$here"; fi
fi

step "미리 빌드한 파일"
tmp="$(mktemp -d)"; trap 'rm -rf "$tmp"' EXIT
payload="$tmp/payload.tar.xz"
if [[ -n "${KAKAOTALK_PAYLOAD:-}" ]]; then cp "$KAKAOTALK_PAYLOAD" "$payload"
else curl -fL --retry 3 -o "$payload" "$PAYLOAD_URL" || die "미리 빌드한 파일을 받지 못했어요."; fi
[[ "$(sha256sum <"$payload" | cut -d' ' -f1)" == "$PAYLOAD_SHA256" ]] || die "받은 파일의 해시가 달라요. 설치를 멈춰요."
mkdir "$tmp/payload"; tar -xf "$payload" -C "$tmp/payload" --no-same-owner

step "카카오톡과 Wine"
# A runner folder is only read by the setup when it creates or updates the prefix.
if [[ -n "$(find "$data/prefixes/KakaoTalk/drive_c" -iname KakaoTalk.exe -print -quit 2>/dev/null)" ]]; then
  echo "카카오톡이 이미 있어요. 로그인과 대화는 그대로 두고 설정만 업데이트해요."
  bash "$here/install.sh" --compositor omarchy
else
  running && die "다른 방식으로 설치한 카카오톡이 켜져 있어요. 끄고 다시 실행하세요."
  bash "$here/install.sh" --compositor omarchy --setup-bottle --backend standalone \
    --runner "$RUNNER" --install-kakaotalk --font-weight medium
fi

step "글자, 최대화, 창 동작 수정"
mkdir -p "$HOME/.local/bin" "$data/bin"
put() { # <mode> <from> <to>: replaced in one step, so a running script is not disturbed
  install -Dm"$1" "$2" "$3.new" && mv -f "$3.new" "$3"
}
for f in "$here"/bin/omarchy-kakaotalk*; do put 755 "$f" "$HOME/.local/bin/${f##*/}"; done
(cd "$tmp/payload" && find . -type f ! -name ktcount.exe ! -path './patched/stock.sha256' -print) | while IFS= read -r f; do
  mode=644; [[ "$f" == ./bin/* ]] && mode=755
  put "$mode" "$tmp/payload/$f" "$data/${f#./}"
done
# Known originals: keep those from earlier builds too.
cp "$tmp/payload/patched/stock.sha256" "$tmp/stock"
[[ ! -f "$data/patched/stock.sha256" ]] || sort -u "$tmp/payload/patched/stock.sha256" "$data/patched/stock.sha256" >"$tmp/stock"
put 644 "$tmp/stock" "$data/patched/stock.sha256"
local_lua="$HOME/.config/hypr/kakaotalk-local.lua"
if [[ -f "$local_lua" ]] && ! cmp -s "$here/extras/omarchy/kakaotalk-local.lua" "$local_lua"; then
  cp "$local_lua" "$local_lua.bak.$(date +%s)"
fi
put 644 "$here/extras/omarchy/kakaotalk-local.lua" "$local_lua"

add_line() { # <file> <pattern already there> <line> [insert after this pattern]
  local file tmpfile
  file="$(readlink -f "$1")"; grep -qE "$2" "$file" && return 0
  tmpfile="$(mktemp "$file.XXXXXX")"
  LINE="$3" AFTER="${4:-}" awk 'BEGIN { after = ENVIRON["AFTER"] } { print } after != "" && !done && $0 ~ after { print ENVIRON["LINE"]; done = 1 }
    END { if (!done) print ENVIRON["LINE"] }' "$file" >"$tmpfile"
  chmod --reference="$file" "$tmpfile"; mv -f "$tmpfile" "$file"
}
add_line "$config" '^[[:space:]]*require\(["'\'']hypr\.kakaotalk-local["'\'']\)' 'require("hypr.kakaotalk-local")' '^[[:space:]]*require[(]["'\'']hypr[.]kakaotalk["'\''][)]'

if ((AUTOSTART)); then
  auto="$HOME/.config/hypr/autostart.lua"
  if [[ -e "$auto" ]]; then
    add_line "$auto" '^[^-]*omarchy-kakaotalk-autostart' 'o.launch_on_start(os.getenv("HOME") .. "/.local/bin/omarchy-kakaotalk-autostart") -- KakaoTalk in the background'
  else skip "자동 시작 ($auto 파일이 없음)"; fi
fi

if ((COUNT)); then put 755 "$tmp/payload/ktcount.exe" "$data/ktcount.exe"; fi

plugins="$HOME/.config/omarchy/plugins"
shell_ready() { omarchy plugin list --json >"$tmp/plugins.json" 2>/dev/null && jq -e 'type == "array"' "$tmp/plugins.json" >/dev/null 2>&1; }
enabled() { jq -e --arg id "$1" 'any(.[]; .id == $id and .enabled)' "$tmp/plugins.json" >/dev/null; }
retry() { # the shell needs a moment to notice a new plugin
  local i
  for i in 1 2 3 4; do "$@" 2>"$tmp/err" && return 0; sleep 1; done
  cat "$tmp/err" >&2; return 1
}
copy_plugin() { # <from> <id>
  mkdir -p "$plugins/$2"; cp -rL "$1/." "$plugins/$2/"
}

if ((BAR || DOCK)); then
  step "상단바와 독"
  if ! shell_ready; then
    skip "상단바 아이콘과 독 배지 (Omarchy 셸이 응답하지 않음)"; BAR=0 DOCK=0
  fi
fi
if ((BAR)); then
  if other="$(jq -er '[.[] | select(.id != "kakaotalk.bar" and (.id | endswith(".kakaotalk")) and .enabled) | .id][0] // empty' "$tmp/plugins.json")"; then
    skip "상단바 아이콘 ($other 이 이미 있음)"
  else
    copy_plugin "$here/extras/omarchy/kakaotalk.bar" kakaotalk.bar
    omarchy-shell shell rescanPlugins >/dev/null 2>&1 || true
    retry omarchy bar put kakaotalk.bar --section right || skip "상단바 아이콘"
  fi
fi
if ((DOCK)); then
  stock=/usr/share/omarchy/shell/plugins/dock; dock="$plugins/kakaotalk.dock"
  if enabled kakaotalk.dock; then echo "독 배지가 이미 있어요."
  elif ! enabled omarchy.dock; then skip "독 배지 (기본 독을 쓰고 있지 않음)"
  else
    mkdir "$tmp/dock"; cp -rL "$stock/." "$tmp/dock/"
    if patch -s -d "$tmp/dock" -p1 <"$here/extras/omarchy/dock.patch" >/dev/null 2>&1; then
      mkdir -p "$tmp/dock/.upstream"; cp "$stock"/{Dock,DockWindow}.qml "$tmp/dock/.upstream/"
      (cd "$stock" && find . -type f | sort | xargs sha256sum) >"$tmp/dock/.upstream/sums"
      jq '.id = "kakaotalk.dock" | .name = "Dock with KakaoTalk badge" | .omarchy.clonedFrom = "omarchy.dock"' \
        "$stock/manifest.json" >"$tmp/dock/manifest.json"
      copy_plugin "$tmp/dock" kakaotalk.dock
      put 755 "$here/extras/omarchy/dock-post-update" "$HOME/.config/omarchy/hooks/post-update.d/kakaotalk-dock"
      omarchy-shell shell rescanPlugins >/dev/null 2>&1 || true
      if retry omarchy plugin enable kakaotalk.dock; then omarchy plugin disable omarchy.dock || true
      else skip "독 배지"; fi
    else skip "독 배지 (이 Omarchy 버전의 독과 맞지 않음)"; fi
  fi
fi

if command -v hyprctl >/dev/null && [[ -n "${HYPRLAND_INSTANCE_SIGNATURE:-}" ]]; then
  hyprctl reload >/dev/null || true
  errors="$(hyprctl configerrors 2>/dev/null | grep -v '^no errors$' | grep -v '^$' || true)"
  [[ -z "$errors" ]] || printf 'Hyprland 설정 오류:\n%s\n' "$errors" >&2
fi

step "끝났어요"
if running; then echo "카카오톡이 켜져 있어요. 껐다 켜면 전부 적용돼요: omarchy-kakaotalk-quit 다음 omarchy-kakaotalk"
else echo "앱 목록에서 '카카오톡'을 켜거나 Super+Shift+K를 누르세요."; fi
((${#skipped[@]})) && printf '넣지 못한 것: %s\n' "${skipped[@]}"
exit 0
