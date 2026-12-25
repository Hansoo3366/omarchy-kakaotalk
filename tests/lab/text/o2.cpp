#include <windows.h>
#include <richedit.h>
#include <stdio.h>
#include <initializer_list>
static void pump(int ms){DWORD t=GetTickCount();MSG m;while(GetTickCount()-t<(DWORD)ms){while(PeekMessageW(&m,0,0,0,PM_REMOVE)){TranslateMessage(&m);DispatchMessageW(&m);}Sleep(5);}}
int main(int c,char**v){LoadLibraryW(L"msftedit.dll");int W=640,H=560;HWND top=CreateWindowExW(0,L"STATIC",L"t",WS_POPUP|WS_VISIBLE,0,0,W,H,0,0,0,0);
 const wchar_t*fn[]={L"맑은 고딕",L"Malgun Gothic",L"맑은 고딕 Semilight",L"Noto Sans CJK KR",L"Noto Sans CJK KR Medium",L"Noto Sans CJK KR Bold",L"Noto Sans CJK JP Medium",L"Segoe UI Symbol",L"Segoe UI Emoji",L"돋움",L"굴림",L"Gulim",L"Dotum",L"Arial",L"Apple SD Gothic Neo",L"System"};
 int i=0;for(auto f:fn){for(int k=0;k<4;k++){HWND h=CreateWindowExW(0,L"RICHEDIT50W",L"",WS_CHILD|WS_VISIBLE|(k==3?0:ES_MULTILINE),k*160,i*35,158,34,top,0,0,0);
   if(k<2){CHARFORMAT2W cf;memset(&cf,0,sizeof cf);cf.cbSize=sizeof(cf);cf.dwMask=CFM_FACE|CFM_SIZE|CFM_CHARSET|(k?CFM_BOLD:0);cf.dwEffects=k?CFE_BOLD:0;cf.bCharSet=HANGEUL_CHARSET;cf.yHeight=195;lstrcpyW(cf.szFaceName,f);SendMessageW(h,EM_SETCHARFORMAT,SCF_ALL,(LPARAM)&cf);}
   else SendMessageW(h,WM_SETFONT,(WPARAM)CreateFontW(-13,0,0,0,400,0,0,0,k==3?HANGEUL_CHARSET:DEFAULT_CHARSET,0,0,0,0,f),1);
   SendMessageW(h,EM_REPLACESEL,1,(LPARAM)L" 😀");if(k==2)SendMessageW(h,EM_REPLACESEL,1,(LPARAM)L"가");}i++;}
 pump(1500);HDC s=GetDC(top),d=CreateCompatibleDC(s);BITMAPINFO b={{40,W,-H,1,32,0}};void*p;SelectObject(d,CreateDIBSection(d,&b,0,&p,0,0));BitBlt(d,0,0,W,H,s,0,0,SRCCOPY);
 SelectObject(d,CreateFontW(-10,0,0,0,400,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"맑은 고딕"));i=0;for(auto f:fn)TextOutW(d,70,35*i+++14,f,lstrlenW(f));GdiFlush();FILE*o=fopen(v[1],"wb");fwrite(p,4,W*H,o);fclose(o);}
