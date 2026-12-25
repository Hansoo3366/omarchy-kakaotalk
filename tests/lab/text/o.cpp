#include <windows.h>
#include <richedit.h>
#include <stdio.h>
static void pump(int ms){DWORD t=GetTickCount();MSG m;while(GetTickCount()-t<(DWORD)ms){while(PeekMessageW(&m,0,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessageW(&m);}Sleep(5);}}
int main(int c,char**v){LoadLibraryW(L"msftedit.dll");int W=420,H=440;HWND top=CreateWindowExW(0,L"STATIC",L"t",WS_POPUP|WS_VISIBLE,0,0,W,H,0,0,0,0);const wchar_t*fn[]={L"맑은 고딕",L"Segoe UI",L"Tahoma",L"Segoe UI Emoji"};HWND h[4];
 for(int i=0;i<4;i++){h[i]=CreateWindowExW(0,L"RICHEDIT50W",L"",WS_CHILD|WS_VISIBLE|ES_MULTILINE,0,i*110,W,108,top,0,0,0);CHARFORMAT2W cf;memset(&cf,0,sizeof cf);cf.cbSize=sizeof(cf);cf.dwMask=CFM_FACE|CFM_SIZE;cf.yHeight=200;lstrcpyW(cf.szFaceName,fn[i]);SendMessageW(h[i],EM_SETCHARFORMAT,SCF_ALL,(LPARAM)&cf);
  const wchar_t*t=L" 😀 안녕😀👍🏽 하이 👨‍👩‍👧❤️🇰🇷 끝\r그냥 글자 abc ㅋㅋ\r(ง •̀_•́)ง ಠ_ಠ ไทย\r가나";for(;*t;t++)SendMessageW(h[i],WM_CHAR,*t,1);SendMessageW(h[i],EM_REPLACESEL,1,(LPARAM)L"😀");}
 pump(1200);HDC s=GetDC(top),d=CreateCompatibleDC(s);BITMAPINFO b={{40,W,-H,1,32,0}};void*p;SelectObject(d,CreateDIBSection(d,&b,0,&p,0,0));BitBlt(d,0,0,W,H,s,0,0,SRCCOPY);GdiFlush();FILE*o=fopen(v[1],"wb");fwrite(p,4,W*H,o);fclose(o);}
