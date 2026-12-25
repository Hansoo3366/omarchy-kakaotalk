#!/usr/bin/env bash
# Builds the patched gdi32, gdiplus and riched20 (32-bit) in a scratch folder.
# usage: build.sh <scratch folder>   needs about 3 GB, git, curl, python, flex, bison, autoconf, gcc
R="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"
S="$(realpath -m "${1:?usage: build.sh <scratch folder>}")"; mkdir -p "$S/wb" && cd "$S/wb" || exit 1
( git -c advice.detachedHead=false clone -q --depth 1 -b experimental-wine-bleeding-edge-11.0-428201-20260904-pdf1645-w0509a0-dd7ac25-v35bdee https://github.com/ValveSoftware/wine.git valve ) &
( mkdir -p llvm; curl -sL -o l.txz https://github.com/mstorsjo/llvm-mingw/releases/download/20261215/llvm-mingw-20261215-msvcrt-ubuntu-22.04-x86_64.tar.xz && echo "3977993456c53a4347f444c103d84db2dc05a83e358c3a30816601ed1ad6a9a7  l.txz" | sha256sum -c && tar xf l.txz -C llvm --strip-components=1 ) &
( python3 -m venv venv && venv/bin/pip -q install fonttools uharfbuzz 2>&1 | grep -v notice; curl -sL https://unicode.org/Public/emoji/latest/emoji-test.txt -o emoji-test.txt ) &
wait
venv/bin/python -I "$R"/tools/emoji/build.py ~/.local/share/omarchy-kakaotalk/prefixes/KakaoTalk/drive_c/windows/Fonts/NotoEmoji-Regular.ttf emoji-test.txt KakaoTalkEmoji.ttf emoji_table.h
cd valve; git apply "$R"/tools/wine-text/emoji.patch; cp ../emoji_table.h include/wine/; (./tools/make_requests; ./tools/make_specfiles; (cd dlls/winevulkan && ./make_vulkan -x vk.xml -X video.xml); autoreconf -f) >../prep.log 2>&1
mkdir -p ../b; cd ../b; export PATH="$S/wb/llvm/bin:$PATH"; ../valve/configure --enable-archs=i386 --disable-tests --without-x --without-freetype --without-vulkan --without-gstreamer --without-wayland --without-opengl --without-alsa --without-pulse --without-cups --without-dbus --without-gnutls --without-sdl --without-udev --without-usb --without-unwind --without-ffmpeg >../conf.log 2>&1
make -j16 dlls/{gdi32/i386-windows/gdi32,gdiplus/i386-windows/gdiplus,riched20/i386-windows/riched20}.dll 2>&1 | grep -E 'error'; ls dlls/{gdi32,gdiplus,riched20}/i386-windows/*.dll
