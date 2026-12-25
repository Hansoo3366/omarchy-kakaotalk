# Omarchy용 추가 기능

저장소의 `install-all.sh`가 모두 설치합니다. 아래는 하나씩 직접 넣는 방법입니다. Omarchy 4.6 / Hyprland 0.57 (Lua 설정)에서 만들고 썼으며, 다른 환경에서는 시험하지 않았습니다.
아래 명령은 저장소 폴더에서 실행합니다.

## 1. 스크립트와 창 규칙

```bash
install -m755 bin/omarchy-kakaotalk* ~/.local/bin/
cp extras/omarchy/kakaotalk-local.lua ~/.config/hypr/
```

`~/.config/hypr/hyprland.lua`의 `require("hypr.kakaotalk")` 다음 줄에 추가:

```lua
require("hypr.kakaotalk-local")
```

로그인할 때 창 없이 시작하려면 `~/.config/hypr/autostart.lua`에 추가:

```lua
o.launch_on_start(os.getenv("HOME") .. "/.local/bin/omarchy-kakaotalk-autostart")
```

## 2. 안 읽은 메시지 수

`tools/ktcount.c`를 32비트 Windows 프로그램으로 빌드해 `~/.local/share/omarchy-kakaotalk/ktcount.exe`에 둡니다.

```bash
i686-w64-mingw32-gcc -O2 tools/ktcount.c -o ~/.local/share/omarchy-kakaotalk/ktcount.exe -luser32
```

카카오톡 프로세스에서 **갯수(숫자)만** 읽습니다. 대화 내용은 읽지 않고, 아무것도 쓰지 않습니다. 위치 값은 2026-12 버전에서 찾은 것이라
카카오톡이 업데이트되면 갯수가 안 나올 수 있습니다. 비공식 방법이니 사용 여부는 직접 판단하세요.

## 3. 상단바 아이콘

```bash
cp -r extras/omarchy/kakaotalk.bar ~/.config/omarchy/plugins/
omarchy bar put kakaotalk.bar --section right
```

## 4. 독 배지

Omarchy 기본 독을 복사한 뒤 `dock.patch`를 적용합니다. 기본 독의 버전이 다르면 패치가 맞지 않을 수 있습니다.

```bash
src=/usr/share/omarchy/shell/plugins/dock; dst=~/.config/omarchy/plugins/kakaotalk.dock
cp -rL "$src" "$dst" && mkdir "$dst/.upstream" && cp "$src"/{Dock,DockWindow}.qml "$dst/.upstream/"
(cd "$src" && find . -type f | sort | xargs sha256sum) > "$dst/.upstream/sums"
patch -d "$dst" -p1 < extras/omarchy/dock.patch
```

`$dst/manifest.json`의 `id`를 `kakaotalk.dock`으로 바꾸고, `omarchy.dock`을 끄고 `kakaotalk.dock`을 켭니다.
`dock-post-update`를 `~/.config/omarchy/hooks/post-update.d/`에 두면 Omarchy 업데이트 때 변경을 옮기고, 안 되면 기본 독으로 되돌립니다.
