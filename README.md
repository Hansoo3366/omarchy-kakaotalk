<div align="center">

![omarchy-kakaotalk banner](assets/banner.png)

<p>
  <a href="https://github.com/Hansoo3366/omarchy-kakaotalk/releases"><img src="https://img.shields.io/badge/Omarchy-4.6%20Verified-FEE500?style=flat-square&logo=archlinux&logoColor=111622" alt="Omarchy 4.6 Verified"></a>
  <a href="#other-distros"><img src="https://img.shields.io/badge/Platform-Arch%20Linux%20%7C%20Hyprland%20%7C%20Niri-1793D1?style=flat-square&logo=linux&logoColor=white" alt="Platform"></a>
  <a href="#architecture"><img src="https://img.shields.io/badge/Runtime-Soda%2011%20(Standalone)-2ea043?style=flat-square" alt="Soda 11 Standalone"></a>
  <a href="LICENSE"><img src="https://img.shields.io/badge/License-MIT%20%2F%20LGPL--2.1-6e7681?style=flat-square" alt="License"></a>
  <a href="https://github.com/minpeter/omarchy-kakaotalk"><img src="https://img.shields.io/badge/Fork%20of-minpeter%2Fomarchy--kakaotalk-30363d?style=flat-square&logo=github" alt="Fork"></a>
</p>

**Omarchy · Arch Linux(Hyprland, Niri, Sway, KDE, GNOME)에서 Windows 카카오톡을**
**스탠드얼론 Soda 11(Bottles·AUR 불필요) + XWayland + Fcitx5로 네이티브처럼 실행하기 위한 오픈소스 설치·패치·통합 모음**

<sub>이 저장소는 <a href="https://github.com/minpeter/omarchy-kakaotalk"><strong>minpeter/omarchy-kakaotalk</strong></a>의 포크(Omarchy 실사용 기능 확장판)입니다.</sub>

[원커맨드 설치](#install) · [주요 기능](#features) · [단축키·명령어](#usage) · [다른 환경 설치](#other-distros) · [기술 배경 및 복구](#details) · [수정 내역](CHANGELOG.md)

</div>

> [!IMPORTANT]
> **면책 및 비개조 안내**
> - 이 프로젝트는 **카카오톡 프로그램 자체를 분석·수정·개조·변조하지 않습니다.** 사용자가 직접 공식 다운로드 서버(`app-pc.kakaocdn.net`)에서 내려받는 **공식 Windows용 카카오톡 원본 그대로**를 리눅스 호환 레이어(Wine / Soda 11) 위에서 원활하게 실행할 수 있도록 리눅스 측 실행 환경·글꼴·창 규칙·데스크톱 통합만 구성합니다.
> - 이 저장소에서 제공하는 DLL 패치는 카카오톡 파일이 아니라 오픈소스 **Wine**의 시스템 DLL(`gdi32`, `gdiplus`, `riched20`)에 적용되는 호환성 패치입니다.
> - 카카오톡 바이너리·아이콘·독점 글꼴·로그인된 prefix는 포함하거나 재배포하지 않으며, Kakao Corp. 또는 Omarchy의 공식 프로젝트가 아닙니다. KakaoTalk 및 관련 상표는 각 권리자(Kakao Corp.)의 자산입니다.

---

<a id="install"></a>

## ⚡ Omarchy에서 한 번에 설치

Omarchy(Hyprland Lua 설정) 환경이라면 아래 **한 줄**로 처음부터 끝까지 설치할 수 있습니다.

```bash
bash <(curl -fsSL https://raw.githubusercontent.com/Hansoo3366/omarchy-kakaotalk/main/install-all.sh)
```

이 스크립트는 다음을 자동으로 구성합니다:

1. **필수 패키지 설치** — 32비트 그래픽·X11·오디오 라이브러리, `fcitx5-hangul`, `noto-fonts-cjk`, `wl-clipboard` 등 (`pacman` 설치 시 비밀번호 입력)
2. **스탠드얼론 Soda 11 & 공식 카카오톡 설치** — Bottles·AUR 없이 `~/.local/share/omarchy-kakaotalk/`에 독립 구성
3. **글자·이모지·최대화·창·포커스 수정 적용** — SHA-256으로 무결성을 검증한 [사전 빌드 릴리스](https://github.com/Hansoo3366/omarchy-kakaotalk/releases)의 Wine 패치 DLL 및 글꼴 설치
4. **Omarchy 데스크톱 통합** — 상단바 아이콘(`kakaotalk.bar`), 독 안 읽은 배지(`kakaotalk.dock` + `omarchy update` 대응 훅), `Super + Shift + K` 글로벌 토글, 로그인 시 백그라운드 자동 시작

> [!TIP]
> **업데이트도 같은 명령으로 안전하게!** 이미 설치된 상태에서 `install-all.sh`를 다시 실행하면 **카카오톡 로그인과 대화 내역은 그대로 둔 채** 스크립트·규칙·패치만 업데이트합니다.

### 설치 옵션 (원하지 않는 기능 제외)

```bash
bash <(curl -fsSL https://raw.githubusercontent.com/Hansoo3366/omarchy-kakaotalk/main/install-all.sh) --no-count --no-dock
```

| 옵션 | 설명 |
| --- | --- |
| `--no-count` | 안 읽은 메시지 수를 읽지 않음 (`ktcount.exe` 미설치 — 카카오톡 프로세스에서 숫자만 읽는 비공식 방식) |
| `--no-bar` | Omarchy 상단바 카카오톡 아이콘(`kakaotalk.bar`)을 설치하지 않음 |
| `--no-dock` | Omarchy 독(Dock) 안 읽은 메시지 배지(`kakaotalk.dock`)를 적용하지 않음 |
| `--no-autostart` | 로그인 시 백그라운드 자동 시작(`autostart.lua`)을 등록하지 않음 |

> 패치된 Wine DLL과 이모지 글꼴을 직접 빌드하고 싶다면 [`tools/wine-text/README.md`](tools/wine-text/README.md)를, Omarchy 추가 기능을 하나씩 수동으로 적용하려면 [`extras/omarchy/README.md`](extras/omarchy/README.md)를 참고하세요.

---

## 🖼️ 데스크톱 통합 미리보기

![Omarchy KakaoTalk desktop preview](assets/preview.png)

---

<a id="features"></a>

## ✨ 이 포크에서 달라진 점

이 저장소는 [minpeter/omarchy-kakaotalk](https://github.com/minpeter/omarchy-kakaotalk)의 포크입니다. 원작의 스탠드얼론 Soda 11 구조와 핵심 최적화(`winebth.sys` 차단, 메모리 경량화, 클립보드 브릿지 등)를 그대로 계승하면서, **Omarchy에서 카카오톡을 매일 쓰며 부딪힌 자잘한 불편함까지 끝까지 해결**했습니다.

### 1. 이모지 깨짐 해결 & 선명한 글꼴
- **이모지·희귀 문자 두부 깨짐(`☒`) 해결**: Wine의 `gdi32.dll`, `gdiplus.dll`, `riched20.dll`을 패치하고 전용 흑백 벡터 이모지 글꼴(`KakaoTalkEmoji.ttf`)과 FontLink를 적용해 말풍선과 채팅 입력창 모두에서 이모지와 특수 기호가 깨지지 않고 출력됩니다. (`bin/omarchy-kakaotalk-text-fix`, [`tools/wine-text`](tools/wine-text/README.md))
- **선명한 한글 가독성**: 호스트 전체 설정을 건드리지 않고 카카오톡 프로세스에만 서브픽셀 폰트 렌더링을 적용합니다. (`tools/wine-text/fontconfig.conf`)

### 2. 네이티브에 가까운 창 · 최대화 · 포커스 · 마우스 동작
- **사진·채팅창 최대화 정상화**: Hyprland 상단바를 제외한 실제 작업 영역(`_NET_WORKAREA` / `_GTK_WORKAREAS_D0`)을 Wine에 알리고 최대화 요청을 직접 처리해, 최대화 시 전체화면으로 갇히거나 닫히지 않던 문제를 해결하고 이전 크기로 매끄럽게 복원합니다. (`bin/omarchy-kakaotalk-screen`)
- **전체화면 창 멈춤 수정**: 누락되어 있던 32비트 X11 라이브러리(`lib32-libxi`, `lib32-libxinerama`, `lib32-libxfixes`, `lib32-libxcursor`, `lib32-libxrandr`, `lib32-libxcomposite`)를 추가했습니다. (`PKGBUILD`, `install-all.sh`)
- **프로필·사진·메뉴 팝업 보호**: Hyprland의 focus-follows-mouse 때문에 마우스가 1px만 벗어나도 팝업이 닫히던 문제를, 카카오톡 창이 2개 이상 열려 있을 때만 클릭 포커스(`follow_mouse = 2`)로 자동 전환해 해결했습니다. (`extras/omarchy/kakaotalk-local.lua`)
- **자체 타이틀바 드래그 이동**: Hyprland 0.57에서 X11 `_NET_WM_MOVERESIZE`가 무시돼 타이틀바 드래그가 안 되던 문제를 상단 스트립 감지로 보완했고, 중복되는 Omarchy 플로팅 타이틀바(`hyprbars`)를 숨겨 닫기 버튼(`×`)이 하나만 보이도록 정리했습니다.
- **마우스 커서 튐(Cursor Warp) 방지**: 카카오톡 창 간 포커스가 빠르게 바뀔 때 커서가 화면 좌상단 등으로 튀지 않도록 Wine 창 활성 중에만 `cursor.no_warps`를 켭니다.
- **조용한 알림 & 원치 않는 본창 팝업 차단**: 다른 앱을 쓰는 도중 새 메시지가 와도 알림 창이 키보드 포커스를 뺏지 않으며, 숨겨둔 본창이 멋대로 화면에 튀어나오지 않도록 `special:kakaotalk-parked`에 조용히 대기시킵니다.
- **다른 앱의 최대화 유지**: 크롬 등을 최대화해 둔 채 채팅방이나 메뉴를 열어도 그 창이 작아지지 않고 카카오톡이 위에 뜹니다. 최대화된 창을 클릭하면 카카오톡은 뒤로 갑니다. (`extras/omarchy/kakaotalk-local.lua`)
- **채팅창 포커스 뺏김 방지**: 다른 앱에 입력하는 도중 새 메시지가 와도 열려 있던 채팅창이 맨 앞으로 튀어나오거나 키보드 포커스를 가져가지 않도록 합니다. 직접 클릭하거나 독·`Alt + Tab`으로 여는 동작은 막지 않습니다. (`extras/omarchy/kakaotalk-local.lua`)
- **키보드 입력 무반응 자동 복구**: 창은 활성 상태인데 X11 키보드 포커스가 유실되어 글자가 쳐지지 않는 현상을 감지해 자동으로 복구합니다. (`bin/omarchy-kakaotalk-focus-fix`)

### 3. Omarchy 데스크톱 통합
- **상단바 위젯 (`kakaotalk.bar`)**: 실행 상태와 실시간 안 읽은 메시지 수를 표시하며, 클릭 한 번으로 카카오톡을 열거나 숨길 수 있습니다.
- **독 안 읽은 배지 (`kakaotalk.dock`)**: Omarchy 기본 독의 카카오톡 아이콘에 안 읽은 메시지 수 배지를 표시합니다. `post-update` 훅(`extras/omarchy/dock-post-update`)이 함께 설치되어 `omarchy update` 이후에도 안전하게 유지하거나 필요 시 기본 독으로 자동 복구합니다.
- **글로벌 토글 (`Super + Shift + K`)**: 어느 워크스페이스에서든 카카오톡을 다른 창 맨 앞으로 불러오거나 다시 숨길 수 있습니다. 켜지는 동안 여러 번 눌러도 `KakaoTalk.exe`가 중복 실행되지 않도록 최대 20초 동안 추가 실행을 막고 "켜는 중" 알림을 보여 줍니다.
- **로그인 시 백그라운드 자동 시작 (`omarchy-kakaotalk-autostart`)**: Fcitx5와 네트워크가 준비될 때까지 기다린 뒤 창을 띄우지 않고 백그라운드로 조용히 실행합니다.
- **링크·폴더 호스트 연결 (`tools/wine-text/xdg-open`)**: 카카오톡 안에서 링크나 수신 폴더를 열 때 Wine 환경 변수가 섞이지 않은 깨끗한 호스트 브라우저·파일 탐색기로 엽니다.

### 4. 기반 프로젝트의 검증된 핵심 최적화
- **Bottles·AUR 불필요**: 스탠드얼론 Soda 11 실행기와 독립 prefix(`~/.local/share/omarchy-kakaotalk/`) 사용 (기존 Bottles prefix도 `--backend auto`로 자동 호환)
- **`wineserver` CPU 폭주 차단**: `winebth.sys` 비활성화로 `wineserver` CPU **98–100% → 1–3%**, `system.reg` **907 MB → 4–5 MB** 유지
- **메모리·프로세스 경량화**: 불필요한 `tabtip.exe`, `winebus`/`winehid`/`wineusb` 비활성화 및 `Fonts/` 경량화로 로그인 상태 **~433 MiB → ~264 MiB PSS**, 유휴 CPU **0.0%** 달성
- **Wayland 스크린샷 `Ctrl+V` 이미지 붙여넣기**: `omarchy-kakaotalk-clip-bridge`가 유휴 CPU 0%로 동작하며 PNG 클립보드를 ~27 ms 만에 `image/bmp`로 브릿지 (카카오톡 활성 시에만 동작)
- **리눅스 폴더 양방향 연결**: Wine `Desktop`/`Downloads`/`Pictures` 등을 실제 `~/` 폴더로 연결하고, 카카오톡 수신 파일을 **`~/Downloads/KakaoTalk`**에서 바로 확인 가능
- **Fcitx5 한글 입력 안정화**: `UseOnTheSpot=True` 및 XWayland 팝업 규칙으로 한글 입력 시 창 요동·포커스 이탈 방지, `Super + W` / `×` 버튼 정상 종료 지원

### 한눈에 보는 문제 해결 요약

| 문제 | 해결 방법 | 관련 파일 |
| --- | --- | --- |
| 이모지·희귀 문자가 `☒`로 깨짐 | Wine `gdi32`·`gdiplus`·`riched20` 패치 + 흑백 벡터 이모지 글꼴 | [`tools/wine-text`](tools/wine-text/README.md), [`bin/omarchy-kakaotalk-text-fix`](bin/omarchy-kakaotalk-text-fix) |
| 글자가 흐릿하게 보임 | 카카오톡 프로세스 전용 서브픽셀 폰트 렌더링 | [`tools/wine-text/fontconfig.conf`](tools/wine-text/fontconfig.conf) |
| 사진 창 최대화 시 전체화면 고정·닫기 불가 | 상단바 제외 작업 영역 통지 + 최대화/복원 직접 처리 | [`bin/omarchy-kakaotalk-screen`](bin/omarchy-kakaotalk-screen) |
| 전체화면 전환 시 창 멈춤 | 누락된 32비트 X11 라이브러리 추가 | [`PKGBUILD`](PKGBUILD), [`install-all.sh`](install-all.sh) |
| 프로필·사진·메뉴 즉시 닫힘, 커서 튐, 타이틀바 드래그 불가, 본창 무단 팝업 | Omarchy Hyprland 동적 창·포커스·드래그 규칙 | [`extras/omarchy/kakaotalk-local.lua`](extras/omarchy/kakaotalk-local.lua) |
| 새 메시지가 오면 채팅창이 앞으로 나와 입력을 뺏음 | 다른 앱 사용 중 채팅창의 활성화 요청 무시 | [`extras/omarchy/kakaotalk-local.lua`](extras/omarchy/kakaotalk-local.lua) |
| 불러온 창이 다른 창 뒤에 남음, 켜는 중 반복 클릭 시 중복 실행 | 맨 앞으로 올리기 + 20초 실행 대기 | [`extras/omarchy/kakaotalk-local.lua`](extras/omarchy/kakaotalk-local.lua) |
| 창이 켜져 있는데 글자가 안 쳐짐 | X11 입력 포커스 자동 감지 및 복구 | [`bin/omarchy-kakaotalk-focus-fix`](bin/omarchy-kakaotalk-focus-fix) |
| 안 읽은 수, 상단바 아이콘, 독 배지, 자동 시작 | Omarchy 셸 플러그인·훅·자동 시작 스크립트 | [`extras/omarchy`](extras/omarchy/README.md), [`tools/ktcount.c`](tools/ktcount.c) |

---

<a id="usage"></a>

## ⌨️ 일상 사용법

| 단축키 / 명령어 | 동작 |
| --- | --- |
| `Super + Shift + K` | 카카오톡 창 열기 / 숨기기 토글 (미실행 시 자동 실행) |
| `Super + W` 또는 `×` 버튼 | 카카오톡 창 숨기기 (백그라운드 유지) |
| `omarchy-kakaotalk` | 카카오톡 실행 또는 트레이·백그라운드에서 본창 복원 |
| `omarchy-kakaotalk-quit` | 카카오톡 및 해당 Wine 프로세스 **완전 종료** |
| `omarchy-kakaotalk --doctor --check-update --network-check` | 컴포지터·Fcitx5·NLM 네트워크·메모리·실행기 버전 종합 진단 |
| `omarchy-kakaotalk-setup --dpi 134` | HiDPI 모니터에서 UI가 작을 때 배율 조정 (기본 96 → 약 1.4배) |
| `omarchy-kakaotalk-setup --font-weight regular\|medium\|bold` | 한글 글꼴 굵기 변경 (기본 `medium`) |
| `omarchy-kakaotalk-setup --prune` | 임시 다운로드 캐시 및 미사용 구버전 Soda 실행기 정리 |

---

<a id="architecture"></a>

## 🏗️ 전체 동작 구조

```mermaid
flowchart LR
  User["사용자 입력<br/>Super+Shift+K · 앱 런처 · 상단바"] --> Launch["bin/omarchy-kakaotalk"]
  Auto["로그인 자동 시작<br/>omarchy-kakaotalk-autostart"] --> Launch

  subgraph Runtime["런타임 & 자동 보정"]
    Launch --> TextFix["omarchy-kakaotalk-text-fix<br/>패치 DLL · 이모지 폰트 검증"]
    Launch --> Screen["omarchy-kakaotalk-screen<br/>작업영역 최대화/복원"]
    Launch --> Clip["omarchy-kakaotalk-clip-bridge<br/>Wayland PNG → BMP"]
    Launch --> Wine["Soda 11 + XWayland<br/>KakaoTalk.exe"]
  end

  subgraph Desktop["Omarchy · Hyprland 통합"]
    Lua["kakaotalk.lua + kakaotalk-local.lua<br/>창 규칙 · 팝업 보호 · 드래그 · 커서튐 방지"] --> Focus["omarchy-kakaotalk-focus-fix<br/>X11 키보드 포커스 복구"]
    Fcitx["Fcitx5 XIM<br/>UseOnTheSpot=True"] --> Wine
    Status["omarchy-kakaotalk-status<br/>(+ 선택 ktcount.exe)"] --> Bar["상단바 위젯<br/>kakaotalk.bar"]
    Status --> Dock["독 배지<br/>kakaotalk.dock"]
  end

  Wine -.-> Status
  Lua -.-> Wine
```

---

<a id="other-distros"></a>

## 🛠️ 다른 환경에서의 설치

`install-all.sh`는 **Omarchy (Hyprland Lua)** 전용입니다. Vanilla Arch, CachyOS, EndeavourOS, Vanilla Hyprland, Niri, Sway, KDE, GNOME 등 다른 환경에서는 아래 원작 방식(`PKGBUILD` 또는 `install.sh`)을 사용하세요.

> **참고**: 아래 방법 A/B는 원작([minpeter/omarchy-kakaotalk](https://github.com/minpeter/omarchy-kakaotalk))의 기본 구성(스탠드얼론 Soda 11, 컴포지터 규칙, Fcitx5 XIM, 클립보드 브릿지, `doctor`)을 설치합니다.

### 방법 A: Arch 공용 `PKGBUILD` (`makepkg -si`, 권장)

Vanilla Arch 등에서는 `/etc/pacman.conf`의 `[multilib]` 저장소가 활성화되어 있어야 32비트 라이브러리(`lib32-*`)가 설치됩니다. (Omarchy·CachyOS·EndeavourOS는 기본 활성화)

```bash
git clone https://github.com/Hansoo3366/omarchy-kakaotalk.git
cd omarchy-kakaotalk
makepkg -si

# 1) 현재 컴포지터(Omarchy Hyprland / Vanilla Hyprland / Niri / 일반 DE) + Fcitx5 XIM 설정
omarchy-kakaotalk-install

# 2) 스탠드얼론 Soda 11 다운로드 + 프리픽스 최적화 + 공식 KakaoTalk 설치
omarchy-kakaotalk-setup --install-kakaotalk --font-weight medium

# 3) 실행 및 상태 진단
omarchy-kakaotalk
omarchy-kakaotalk --doctor --check-update --network-check
```

패키지 제거는 `pacman -Rns omarchy-kakaotalk`으로 깔끔하게 정리할 수 있습니다.

### 방법 B: 저장소에서 직접 실행 (기존 Bottles prefix 자동 호환)

```bash
# 호스트 컴포지터 + Fcitx5 + ~/.local/bin 런처만 적용
./install.sh

# 프리픽스 생성·최적화·카카오톡 설치까지 한 번에 구성
./install.sh --setup-bottle --install-kakaotalk --font-weight medium
```

기존 `~/.local/share/bottles/bottles/KakaoTalk`이 있는 사용자는 `--backend auto`(기본값)가 기존 Bottles prefix를 자동 감지해 로그인·대화 데이터를 유지합니다. 신규 설치는 Bottles 없이 `~/.local/share/omarchy-kakaotalk/`에 스탠드얼론 Soda 11로 구성됩니다.

<details>
<summary><b>setup / install 주요 옵션 및 적용 범위 보기</b></summary>

#### `omarchy-kakaotalk-setup` / `./setup-bottle.sh` 옵션
- `--backend auto|standalone|bottles` (기본 `auto`: 기존 Bottles가 있으면 유지, 신규 설치는 `standalone`)
- `--compositor auto|omarchy|hyprland|niri|none` (`install.sh` 컴포지터 수동 지정)
- `--font-weight regular` (`Noto Sans CJK KR DemiLight`) / `medium` (`Noto Sans CJK KR Medium`, 기본) / `bold` (`Noto Sans CJK KR Black`)
- `--font-family "<이름>"` (직접 글꼴 패밀리 지정)
- `--renderer auto|gl|gdi` (기본 `auto`: 하드웨어 GPU는 `gl`, `llvmpipe` 등 소프트웨어 GL 환경은 자동으로 `gdi` 선택)
- `--dpi 134` (HiDPI 모니터에서 작게 보일 때)
- `--check-runner-update` / `--update-runner` (`--runner-channel auto|stable|experimental`로 Soda 11 업데이트 확인, MD5 검증 및 자동 CoW 백업 후 안전 전환)
- `--prune` (`--prune-cache` + `--prune-runners`: 임시 다운로드 아카이브 및 미사용 구버전 `soda-*` 실행기 정리)

#### `install.sh`가 멱등적으로 적용하는 항목
- **Omarchy Hyprland**: `hypr/kakaotalk.lua` → `~/.config/hypr/kakaotalk.lua` 및 `hyprland.lua`에 `require("hypr.kakaotalk")`
- **Vanilla Hyprland**: `hypr/kakaotalk.conf` → `~/.config/hypr/kakaotalk.conf` 및 `hyprland.conf`에 `source`
- **Niri**: `niri/kakaotalk.kdl` → `~/.config/niri/kakaotalk.kdl` 및 `config.kdl`에 `include "kakaotalk.kdl"`
- **Fcitx5**: `fcitx5/conf/xim.conf` → `~/.config/fcitx5/conf/xim.conf`에 `UseOnTheSpot=True` 병합
- **CLI 런처**: `omarchy-kakaotalk`, `omarchy-kakaotalk-clip-bridge`, `omarchy-kakaotalk-doctor`, `omarchy-kakaotalk-setup` (`clip-bridge`는 Hyprland·Niri·Sway 포커스 감지 지원)

#### 테스트 실행
```bash
bash tests/install.test.sh
```

</details>

### 상태 진단 (`doctor`)

```bash
omarchy-kakaotalk --doctor --check-update --network-check
# 또는 저장소에서 직접 실행:
./doctor.sh --check-update --network-check
```

컴포지터 설정(`kakaotalk.lua` / `kakaotalk.conf` / `kakaotalk.kdl`), Fcitx5 XIM(`UseOnTheSpot=True`), 프리픽스 메모리·드라이버 최적화, Windows **NLM**(Network List Manager: `netprofm.dll` + `nsiproxy`/`NDIS`), 실시간 PSS/RSS 메모리·`wineserver` CPU, 디스크 사용량과 Soda 11 최신 버전을 한 번에 점검합니다.

---

## 📊 검증 결과 및 알려진 한계

### 주요 측정 결과
- **`wineserver` CPU**: 코어 1개 기준 **98–100% → 1–3%** (`winebth.sys` 차단, `system.reg` **907 MB → 4–5 MB**)
- **메모리·프로세스 (로그인 상태)**: `bottles-cli` 경유(~433 MiB PSS / 11개) → 최적화 후 **~264 MiB PSS / 8개 프로세스** (약 **169 MiB PSS 절감**)
- **반응성 (`llvmpipe` VM 실측)**: 한글/영문 타이핑 지연 `p50` **52–58 ms → 31–33 ms**, 채팅방 재오픈 **1,228 ms → 810 ms**, 유휴 `KakaoTalk.exe` CPU **9.7% → 0.0%**
- **네트워크 복구**: 기본 라우트 삭제 및 TCP 소켓 강제 종료 후 복구 시 **4초 이내 자동 재연결**
- **클립보드 이미지 붙여넣기**: 스크린샷 촬영 직후 Wayland PNG → `image/bmp` 변환 **~27 ms** (유휴 CPU 0%)

### 검증 환경
- **이 포크의 추가 기능**: **Omarchy 4.6** (Hyprland 0.57, Lua 설정)에서 실사용 및 빈 홈 디렉터리 신규 설치(로그인 화면까지)로 확인했습니다. 다른 PC나 다른 배포판에서는 아직 검증하지 않았습니다.
- **기반 설정**: Omarchy `4.6.0-1` / Hyprland `0.57.2-12` / Linux `7.3.6-15-omarchy` / Soda 11 (`soda-11.0-10`, `soda-11.0-39-experimental`, `soda-11.0-5`) / Fcitx5 `5.1.24` / 카카오톡 `26.10.0.5364` 기준 검증.

### 알려진 한계
- **이모지 색상**: Wine Win32 GDI 제약으로 유니코드 이모지는 **흑백 벡터**로 표시됩니다. 친구 검색창 같은 일부 작은 입력칸에서는 이모지가 깨질 수 있습니다.
- **안 읽은 메시지 수 (`ktcount.exe`)**: 카카오톡 프로세스 메모리에서 숫자만 읽는 비공식 방식이며(대화 내용 미접근, 쓰기 없음), 카카오톡 업데이트 시 오프셋이 바뀌어 숫자가 표시되지 않을 수 있습니다. 원하지 않으면 `--no-count`로 설치하세요.
- **사전 빌드 Wine 패치**: `install-all.sh`의 사전 빌드 DLL은 `soda-11.0-10` 기준이며, 실행기 버전이 바뀌면 SHA-256 검사 후 경고를 띄웁니다. 다른 Wine 버전을 쓴다면 [`tools/wine-text`](tools/wine-text/README.md)에서 다시 빌드해야 합니다.
- **미검증 영역**: 음성·영상 통화, 블루투스 이어폰 통화, 브라우저 `kakaotalk://` 외부 링크 실행, Flatpak Bottles 환경.

---

## 📁 저장소 구조

```text
omarchy-kakaotalk/
├── install-all.sh          # Omarchy 원커맨드 전체 설치·업데이트 스크립트
├── install.sh              # 컴포지터(Omarchy/Hyprland/Niri) + Fcitx5 + 기본 런처 설치
├── setup-bottle.sh         # 스탠드얼론 Soda 11 / Bottles 프리픽스 구성·최적화·업데이트
├── doctor.sh               # 종합 상태 진단 도구
├── CHANGELOG.md            # 수정 내역
├── PKGBUILD                # Arch Linux 패키지 빌드 스크립트
├── bin/
│   ├── omarchy-kakaotalk             # 메인 런처 (XWayland, 환경 정리, 서브픽셀 폰트)
│   ├── omarchy-kakaotalk-text-fix    # Wine 패치 DLL·이모지 폰트 자동 검증·적용
│   ├── omarchy-kakaotalk-screen      # 작업 영역 통지 및 최대화/복원 처리기
│   ├── omarchy-kakaotalk-focus-fix   # X11 키보드 포커스 유실 자동 복구
│   ├── omarchy-kakaotalk-clip-bridge # Wayland PNG → BMP 클립보드 브릿지
│   ├── omarchy-kakaotalk-status      # 상단바·독용 상태/안 읽은 수 피드
│   ├── omarchy-kakaotalk-autostart   # Fcitx5·네트워크 대기 후 백그라운드 자동 시작
│   └── omarchy-kakaotalk-quit        # 카카오톡 및 Wine 프로세스 완전 종료
├── extras/omarchy/
│   ├── kakaotalk-local.lua           # 팝업 보호, 포커스 뺏김·커서 튐 방지, 타이틀바 드래그, Super+Shift+K
│   ├── kakaotalk.bar/                # Omarchy 상단바 QML 위젯
│   ├── dock.patch & dock-post-update # Omarchy 독 배지 패치 및 업데이트 유지 훅
│   └── README.md                     # Omarchy 추가 기능 수동 설치 가이드
├── tools/
│   ├── wine-text/                    # Wine gdi32/gdiplus/riched20 이모지 패치 & 폰트 설정
│   ├── emoji/                        # 흑백 이모지 폰트·테이블 빌더
│   ├── ktcount.c                     # 안 읽은 메시지 수 리더 (선택 기능)
│   └── make-payload                  # 사전 빌드 릴리스 페이로드 패키저
├── hypr/ & niri/ & fcitx5/           # 컴포지터별 창 규칙 및 Fcitx5 XIM 설정
└── docs/upstream-wine-reports.md     # Wine 업스트림 버그 리포트 초안
```

---

<a id="details"></a>

## 📚 상세 기술 배경 및 트러블슈팅

아래 내용은 기반 프로젝트([minpeter/omarchy-kakaotalk](https://github.com/minpeter/omarchy-kakaotalk))에서 기록한 원인 분석, 세부 설정, 백업·복구 절차와 업스트림 기여 현황입니다. 필요한 항목만 펼쳐서 참고하세요.

### 업스트림 기여 현황

범용적으로 도움이 되는 우회(workaround)는 업스트림에 직접 기여·리포트하고 있습니다:
- **Omarchy (`omacom/omarchy`)**
  - [PR #23173](https://github.com/omacom/omarchy/pull/23173): Fcitx5 XWayland/XIM 팝업(`class = "^fcitx$"`) 기본 `float`/`no_focus`/무장식/`hyprbars:no_bar` 규칙 추가
  - [PR #18749](https://github.com/omacom/omarchy/pull/18749): 플로팅 워크스페이스에서 자체 플로팅 다이얼로그·팝업 크기 보존 (`float = false` + `window.open_early`)
- **Wine (`bugs.winehq.org`)**
  - [docs/upstream-wine-reports.md](docs/upstream-wine-reports.md): `winex11.drv` Wayland `image/png` → `CF_DIB` 변환(Bug #37418) 및 `winebth.sys` 비페어링 BLE 회전 MAC `Enum\WINEBTH` 폭증 리포트 초안

<a id="lag"></a>
<details>
<summary><b>화면이 주기적으로 멈췄던 원인 (<code>winebth.sys</code> &amp; <code>wineserver</code> CPU 100% 분석)</b></summary>

### 증상 및 측정 결과

카카오톡 입력이 느리고 일정 주기로 화면이 멈추며, 다른 앱에서 돌아왔을 때 창 갱신이 크게 지연되던 원인을 `perf`와 디버그 심볼로 추적했습니다.

| 항목 | 정리 전 | 정리·재실행 후 |
| --- | --- | --- |
| `system.reg` | 907,344,566 bytes | 초기 정리 직후 4,250,629 bytes; 실행기 초기화 후 약 5.8 MB |
| `WINEBTH` 기록 | 903,093,937 bytes, 141,592개 섹션 | 대량 누적분 제거, 드라이버 로딩 차단 |
| `wineserver` CPU (1코어 기준) | 약 98–100% | 시작 부하 이후 약 1–3% |

`perf` 프로파일링 결과 CPU 대부분이 `periodic_save → save_branch → save_subkeys → dump_value` 경로에서 30초마다 거대한 레지스트리를 직렬화하는 데 쓰이고 있었으며, 전체 레지스트리의 99.5%가 `HKEY_LOCAL_MACHINE\System\ControlSet001\Enum\WINEBTH`였습니다.

</details>

<a id="bluetooth"></a>
<details>
<summary><b>Wine 블루투스(<code>winebth.sys</code>) 차단 방법</b></summary>

`Start=4` 서비스 비활성화만으로는 드라이버가 다시 로드될 수 있으므로 **DLL Override(`winebth.sys=`)가 핵심**입니다.

```text
WINEDLLOVERRIDES=winebth.sys=;winemenubuilder=''
```

- 스탠드얼론 런처(`bin/omarchy-kakaotalk`)와 `setup-bottle.sh`는 이 설정을 자동 적용합니다.
- 이 설정은 Wine 내부 Windows 앱의 직접 Bluetooth 접근만 막으며, Linux 호스트의 Bluetooth 서비스나 오디오 출력 설정은 건드리지 않습니다.
- Soda 로그에 `ZwLoadDriver ... winebth ... c0000142`가 출력되는 것은 의도된 차단 결과입니다.

</details>

<a id="ime"></a>
<details>
<summary><b>한글 입력(Fcitx5) · 창 요동 · <code>Super+W</code> 닫기 해결 원리</b></summary>

<a id="typing-close"></a>

1. **한글 입력 시 창 요동 해결**: Fcitx5 XIM 기본값(`UseOnTheSpot=False`)에서는 XWayland 앱에 한글을 칠 때마다 `Fcitx5 Input Window`(`WM_CLASS="fcitx"`)가 타일링 슬롯에 끼어들었다 빠지며 창이 요동칩니다. `fcitx5/conf/xim.conf`에 `UseOnTheSpot=True`를 병합하고, Hyprland에서 `class = "^fcitx$"` 창에 `float`, `no_focus`, `no_anim`, `border_size = 0`을 적용해 해결합니다.
2. **`Super + W` / `×` 버튼 닫기 해결**: Hyprland가 보내는 X11 `WM_DELETE_WINDOW`를 카카오톡(채팅방 및 트레이 연동 본창)이 무시하므로, `hypr/kakaotalk.lua`가 카카오톡 창에 한해 실제 `Alt_L + F4` 키 이벤트를 전달합니다.
3. **한/영 전환 예시**: `~/.config/hypr/bindings.lua`에서 `o.bind("SHIFT + SPACE", "Toggle Korean IME", "fcitx5-remote -t")`처럼 바인딩할 수 있으며, Omarchy 기본 `omarchy-fcitx5.service` 환경 변수(`XMODIFIERS=@im=fcitx`)를 그대로 사용합니다.

</details>

<a id="dpi"></a>
<details>
<summary><b>HiDPI 모니터에서 화면이 너무 작을 때 (DPI 134 조정)</b></summary>

Omarchy 기본 설정인 `xwayland.force_zero_scaling = true` 때문에 고배율 모니터에서 XWayland 창이 1배율로 작게 보일 수 있습니다. Hyprland 전역 배율을 건드리지 않고 카카오톡 prefix의 Wine DPI만 약 1.4배(`134`)로 올릴 수 있습니다:

```bash
omarchy-kakaotalk-quit
omarchy-kakaotalk-setup --dpi 134
omarchy-kakaotalk
```

원래 크기로 되돌리려면 `--dpi 96`으로 다시 실행하세요. (Bottles 사용자는 Bottle 디스플레이 설정에서 `custom_dpi: 134` 및 `HKCU\Control Panel\Desktop\LogPixels = 0x86`을 함께 변경한 뒤 완전 종료·재실행합니다.)

</details>

<a id="window"></a>
<details>
<summary><b>Wine 빈 데스크톱 창 숨기기 및 워크스페이스 규칙</b></summary>

Wine의 `explorer.exe /desktop`이 생성하는 제목 없는 작은 보조 창(`100×13` / `160×20`)은 `/proc/<pid>/cmdline`으로 정확히 판별해 `special:kakaotalk-wine-shell` 워크스페이스로 격리하고 투명화(`opacity = "0.0 override 0.0 override"`, `no_focus = true`)합니다. 이를 통해 타일링(`dwindle`)·스크롤링(`scrolling`)·플로팅(`floating`) 모든 모드에서 보이지 않으면서도 QR 로그인·설정·이모티콘 피커 같은 카카오톡 자체 팝업은 정상 표시됩니다.

</details>

<a id="recovery"></a>
<details>
<summary><b>진단 · 전체 백업 · 레지스트리 복구 절차 (기존 Bottles prefix 포함)</b></summary>

### 상태 점검
```bash
# 스탠드얼론 / Bottles 통합 진단
omarchy-kakaotalk --doctor --check-update --network-check

# 레지스트리 크기 및 wineserver CPU 수동 확인 (Bottles 기준 예시)
stat -c '%s bytes %n' "$HOME/.local/share/bottles/bottles/KakaoTalk/system.reg"
ps -C wineserver -o pid,etime,pcpu,args
```

### 안전 종료 및 CoW 전체 백업 (Bottles + Soda 예시)
실행 중인 prefix의 레지스트리를 직접 편집하지 말고, 먼저 대상 prefix의 `wineserver`만 종료·대기(`-k`, `-w`)한 뒤 백업합니다. (다른 Bottle까지 종료하는 `pkill wineserver`는 사용하지 마세요.)

```bash
(
set -euo pipefail
bottle="$HOME/.local/share/bottles/bottles/KakaoTalk"
wineserver_bin="$HOME/.local/share/bottles/runners/soda-11.0-5/bin/wineserver"
test -f "$bottle/bottle.yml" && test -f "$bottle/system.reg" && test -x "$wineserver_bin"
env WINEPREFIX="$bottle" "$wineserver_bin" -k
env WINEPREFIX="$bottle" "$wineserver_bin" -w

backup_dir="$(mktemp -d "$HOME/kakaotalk-backup-XXXXXX")"
cp -a --reflink=auto "$bottle" "$backup_dir/KakaoTalk"
printf '전체 백업 완료: %s\n' "$backup_dir"
)
```

> 백업 디렉터리에는 대화·계정 정보가 들어 있으므로 외부에 공유하지 마세요. 이미 누적된 `HKLM\System\ControlSet001\Enum\WINEBTH`를 정리할 때는 반드시 오프라인 복사본에서 검증 후 원자적으로 교체해야 합니다.

</details>

<a id="bottle"></a>
<a id="reference"></a>
<a id="limits"></a>
<details>
<summary><b>세부 Bottle / 레지스트리 / 환경 변수 참고 기록</b></summary>

- **Wine 실행 환경**: XWayland 강제(`WAYLAND_DISPLAY` 해제), `XMODIFIERS=@im=fcitx`, `vblank_mode=0`, `QSG_RENDER_LOOP=threaded`, `QSG_RHI_BACKEND=opengl`, `QT_OPENGL=desktop`, `QT_QUICK_BACKEND=rhi`
- **비활성화 드라이버·데몬**: `winebth.sys=;winebus.sys=;winehid.sys=;wineusb.sys=;tabtip.exe=;winemenubuilder=` (네트워크 자동 재연결용 `nsiproxy`, `ndis`, `netprofm`은 유지)
- **실행 파일 탐색 경로**: `drive_c/users/<USER|steamuser>/AppData/Local/Programs/Kakao/KakaoTalk/bin/KakaoTalkUI.exe` 및 `Program Files (x86)/Kakao/KakaoTalk/KakaoTalk.exe`
- **상세 확인일**: 초기 기록 2026-09-16 / 원작 최종 확인 2026-12-14 / 이 포크 기능 통합 2026-12-25 (이후 변경은 [수정 내역](CHANGELOG.md) 참고)

</details>

---

## 🤝 크레딧 및 라이선스

- **원작 프로젝트**: [minpeter/omarchy-kakaotalk](https://github.com/minpeter/omarchy-kakaotalk) (MIT License, `Copyright (c) 2026 minpeter`) — 스탠드얼론 Soda 11 구성, `winebth.sys` 차단 및 메모리 최적화, 컴포지터 규칙, Fcitx5 XIM, 클립보드 브릿지, `doctor` 등 핵심 기반을 제공했습니다.
- **이 포크([Hansoo3366/omarchy-kakaotalk](https://github.com/Hansoo3366/omarchy-kakaotalk))**: 원작을 기반으로 Omarchy 원커맨드 설치(`install-all.sh`), Wine 이모지·글꼴 패치, 작업영역 최대화·포커스·팝업·타이틀바 드래그 수정, 상단바 위젯·독 배지·자동 시작 기능을 추가했습니다.
- **라이선스**:
  - Wine 패치([`tools/wine-text/emoji.patch`](tools/wine-text/emoji.patch)): **LGPL-2.1-or-later** (Wine 라이선스 준수)
  - Omarchy 독 패치([`extras/omarchy/dock.patch`](extras/omarchy/dock.patch)): **MIT** (Omarchy 라이선스 준수)
  - 그 외 모든 스크립트 및 설정: **[MIT License](LICENSE)** (원작자 저작권 표기 보존)
