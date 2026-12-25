// Stand-in for KakaoTalk's window behaviour: main -> profile popup -> photo viewer.
#include <windows.h>
#include <shellapi.h>
#include <stdio.h>
static HWND M,P,V,K; static int viewer_titled=0,msgmode=0; static FILE*L;
static void lg(const char*s){fprintf(L,"%lu %s\n",GetTickCount(),s);fflush(L);}
static HWND mk(const wchar_t*c,const wchar_t*t,DWORD st,DWORD ex,int x,int y,int w,int h,HWND o){HWND r=CreateWindowExW(ex,c,t,st,x,y,w,h,o,0,GetModuleHandleW(0),0);ShowWindow(r,SW_SHOW);SetForegroundWindow(r);return r;}
static LRESULT CALLBACK pr(HWND h,UINT m,WPARAM w,LPARAM l){
 int x=(short)LOWORD(l),y=(short)HIWORD(l); RECT r;
 switch(m){
 case WM_ACTIVATE: if(LOWORD(w)==WA_INACTIVE){ if(h==P){lg("profile lost focus");if((HWND)l!=V)PostMessageW(h,WM_CLOSE,0,0);} else if(h==V){lg("viewer lost focus");PostMessageW(h,WM_CLOSE,0,0);} else if(h==K){lg("menu lost focus");PostMessageW(h,WM_CLOSE,0,0);} } return 0;
 case WM_SETCURSOR: if(LOWORD(l)==HTCLIENT){POINT p;GetCursorPos(&p);ScreenToClient(h,&p);SetCursor(LoadCursorW(0,h==M&&p.y>500?(LPCWSTR)IDC_HAND:(LPCWSTR)IDC_ARROW));return 1;} break;
 case WM_NCHITTEST: {LRESULT q=DefWindowProcW(h,m,w,l);if(q!=HTCLIENT)return q;GetWindowRect(h,&r);return (h==M&&y-r.top<30&&x<r.right-100)?HTCAPTION:HTCLIENT;}
 case WM_LBUTTONDOWN: { char b[80];sprintf(b,"down %s %d,%d",h==M?"main":h==P?"profile":h==V?"viewer":"menu",x,y);lg(b); SetCapture(h); return 0;}
 case WM_MOUSEMOVE: if((w&MK_LBUTTON)&&h==M) {static int n;if(n++<3)lg("select-drag move");} return 0;
 case WM_LBUTTONUP: { char b[80];ReleaseCapture();sprintf(b,"up %s %d,%d",h==M?"main":h==P?"profile":h==V?"viewer":"menu",x,y);lg(b);
   GetWindowRect(M,&r);
   if(h==M&&y>100&&y<200){P=mk(L"kt",L"",WS_POPUP,0,r.left+60,r.top+60,340,500,M);lg("profile open");}
   if(h==P){V=mk(L"kt",viewer_titled?L"Photo":L"",WS_POPUP,0,r.left-200,r.top+20,700,520,viewer_titled?0:M);lg("viewer open");}
   return 0;}
 case WM_RBUTTONUP: GetWindowRect(M,&r);K=mk(L"kt",L"",WS_POPUP,WS_EX_TOOLWINDOW,r.left+x,r.top+y,160,120,M);lg("menu open");return 0;
 case WM_CLOSE: if(h==M){lg("main close request");ShowWindow(h,SW_HIDE);if(msgmode)SetTimer(h,2,4000,0);return 0;} DestroyWindow(h);return 0;
 case WM_DESTROY: if(h==P){lg("profile closed");P=0;} if(h==V){lg("viewer closed");V=0;} if(h==K){lg("menu closed");K=0;} return 0;
 case WM_TIMER: if(w==2){KillTimer(h,2);lg("message: main shown");if(msgmode==1)ShowWindow(h,SW_SHOWMINNOACTIVE);else{ShowWindow(h,SW_SHOW);SetForegroundWindow(h);}return 0;} if(w==3){KillTimer(h,3);lg("launched again");ShowWindow(h,SW_RESTORE);SetForegroundWindow(h);return 0;} {HWND t=CreateWindowExW(WS_EX_TOPMOST|WS_EX_TOOLWINDOW|WS_EX_NOACTIVATE,L"kt",L"",WS_POPUP,1600,900,300,110,0,0,0,0);ShowWindow(t,SW_SHOWNOACTIVATE);lg("toast open");KillTimer(h,1);return 0;}
 case WM_APP: SetTimer(h,3,200,0);return 0;
 case WM_CHAR: {char b[40];sprintf(b,"char %04x",(unsigned)w);lg(b);return 0;}
 }
 return DefWindowProcW(h,m,w,l);}
int WINAPI WinMain(HINSTANCE i,HINSTANCE p,LPSTR c,int n){WNDCLASSW k={0};k.lpfnWndProc=pr;k.hInstance=i;k.lpszClassName=L"kt";k.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassW(&k);
 {HWND o=FindWindowW(L"kt",L"\xCE74\xCE74\xC624\xD1A1");if(o){PostMessageW(o,WM_APP,0,0);return 0;}}
 L=fopen("C:\\kt.log","w");viewer_titled=strstr(c,"titled")!=0;
 M=mk(L"kt",L"\xCE74\xCE74\xC624\xD1A1",WS_POPUP|WS_THICKFRAME,WS_EX_APPWINDOW,600,200,392,642,0);lg("main open");
 {NOTIFYICONDATAW t={0};t.cbSize=sizeof t;t.hWnd=M;t.uID=1;t.uFlags=NIF_ICON|NIF_TIP;t.hIcon=LoadIconW(0,(LPCWSTR)IDI_APPLICATION);lstrcpyW(t.szTip,L"KakaoTalk");Shell_NotifyIconW(NIM_ADD,&t);}
 msgmode=strstr(c,"msgmin")?1:strstr(c,"msgshow")?2:0;
 if(strstr(c,"toast"))SetTimer(M,1,9000,0);
 MSG m;while(GetMessageW(&m,0,0,0)>0){TranslateMessage(&m);DispatchMessageW(&m);}return 0;}
