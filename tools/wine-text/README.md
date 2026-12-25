Emoji and rare characters in KakaoTalk (gdi32.dll, gdiplus.dll and riched20.dll of the Wine runner)

Base: ValveSoftware/wine 0509a0b64a4852741364c95bcdc67ae8f74ef11d (what soda-11.0-10 is built from).
1. `tools/emoji/build.py NotoEmoji-Regular.ttf emoji-test.txt KakaoTalkEmoji.ttf emoji_table.h`
2. Apply `emoji.patch`, put `emoji_table.h` in `include/wine/`.
3. `tools/make_requests`, `tools/make_specfiles`, `(cd dlls/winevulkan && ./make_vulkan -x vk.xml -X video.xml)`, `autoreconf -f`, `configure --enable-archs=i386`, then
   `make dlls/gdi32/i386-windows/gdi32.dll dlls/gdiplus/i386-windows/gdiplus.dll dlls/riched20/i386-windows/riched20.dll`, strip.
4. Put the DLLs in `~/.local/share/omarchy-kakaotalk/patched/dll/`, the font and those in `links.txt` in
   `patched/fonts/`, and the sha256 of the unpatched DLLs in `patched/stock.sha256`.
   `bin/omarchy-kakaotalk-text-fix` installs them at every start and reports an unknown Wine version.
