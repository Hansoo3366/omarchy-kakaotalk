// Photo viewer stand-in. arg: "api" = ShowWindow(MAXIMIZE), "pos" = SetWindowPos to the work area.
#include <windows.h>
#include <stdio.h>
#include <string.h>
static HWND M,V;static FILE*L;static int pos,big,mmi,cap;
static void lg(const char*s){RECT r={0};if(V)GetWindowRect(V,&r);fprintf(L,"%s | rect %ld,%ld %ldx%ld zoomed %d\n",s,r.left,r.top,r.right-r.left,r.bottom-r.top,V?IsZoomed(V):0);fflush(L);}
static LRESULT CALLBACK pr(HWND h,UINT m,WPARAM w,LPARAM l){RECT r;GetClientRect(h,&r);int x=(short)LOWORD(l),y=(short)HIWORD(l);
 if(h==V&&(m==WM_NCLBUTTONDOWN||m==WM_LBUTTONDOWN||m==WM_ACTIVATE||m==WM_CAPTURECHANGED||m==WM_SYSCOMMAND||m==WM_MOUSEACTIVATE)){char b[80];sprintf(b,"msg %04x w %lx %d,%d",m,(long)w,x,y);lg(b);}
 if(m==WM_GETMINMAXINFO&&mmi){MONITORINFO q={sizeof q};GetMonitorInfoW(MonitorFromWindow(h,2),&q);MINMAXINFO*i=(void*)l;i->ptMaxPosition.x=q.rcWork.left-q.rcMonitor.left;i->ptMaxPosition.y=q.rcWork.top-q.rcMonitor.top;i->ptMaxSize.x=q.rcWork.right-q.rcWork.left;i->ptMaxSize.y=q.rcWork.bottom-q.rcWork.top;return 0;}
 if(m==WM_NCCALCSIZE&&cap&&w)return 0;
 switch(m){case WM_LBUTTONDOWN:SetCapture(h);return 0;
 case WM_LBUTTONUP:ReleaseCapture();if(h==M){V=CreateWindowExW(WS_EX_APPWINDOW,L"kt",L"Photo",(cap?WS_CAPTION:0)|WS_POPUP|WS_THICKFRAME|WS_MAXIMIZEBOX|WS_MINIMIZEBOX|WS_SYSMENU,700,200,700,520,0,0,GetModuleHandleW(0),0);ShowWindow(V,SW_SHOW);SetForegroundWindow(V);lg("open");return 0;}
  {char b[80];sprintf(b,"click %d,%d client %ldx%ld",x,y,r.right,r.bottom);lg(b);}
  if(y<40&&x>=r.right-40){DestroyWindow(h);return 0;}
  if(y<40&&x>=r.right-80){if(pos){static RECT o;RECT a;if(!big){GetWindowRect(h,&o);SystemParametersInfoW(SPI_GETWORKAREA,0,&a,0);}else a=o;big=!big;SetWindowPos(h,0,a.left,a.top,a.right-a.left,a.bottom-a.top,SWP_NOZORDER);}else ShowWindow(h,IsZoomed(h)?SW_RESTORE:SW_MAXIMIZE);SetTimer(h,1,900,0);}return 0;
 case WM_TIMER:KillTimer(h,1);lg("settled");return 0;
 case WM_KEYDOWN:if(w==VK_ESCAPE){lg("esc");DestroyWindow(h);}return 0;
 case WM_CLOSE:lg("close request");DestroyWindow(h);return 0;
 case WM_DESTROY:if(h==V){V=0;lg("closed");}return 0;
 case WM_SIZE:InvalidateRect(h,0,1);return 0;
 case WM_PAINT:{PAINTSTRUCT p;HDC d=BeginPaint(h,&p);RECT q={r.right-40,0,r.right,40};HBRUSH b=CreateSolidBrush(RGB(255,0,0));FillRect(d,&q,b);DeleteObject(b);q.left-=40;q.right-=40;b=CreateSolidBrush(RGB(0,0,255));FillRect(d,&q,b);DeleteObject(b);EndPaint(h,&p);return 0;}}
 return DefWindowProcW(h,m,w,l);}
int WINAPI WinMain(HINSTANCE i,HINSTANCE p,LPSTR c,int n){WNDCLASSW k={0};k.lpfnWndProc=pr;k.hInstance=i;k.lpszClassName=L"kt";k.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);RegisterClassW(&k);pos=strstr(c,"pos")!=0;mmi=strstr(c,"mmi")!=0;cap=strstr(c,"cap")!=0;L=fopen("C:\\kt.log","w");
 M=CreateWindowExW(WS_EX_APPWINDOW,L"kt",L"\xCE74\xCE74\xC624\xD1A1",WS_POPUP|WS_THICKFRAME,200,200,392,642,0,0,i,0);ShowWindow(M,SW_SHOW);SetForegroundWindow(M);{RECT a;char b[80];SystemParametersInfoW(SPI_GETWORKAREA,0,&a,0);sprintf(b,"work %ld,%ld-%ld,%ld",a.left,a.top,a.right,a.bottom);lg(b);}MSG m;while(GetMessageW(&m,0,0,0)>0){TranslateMessage(&m);DispatchMessageW(&m);}return 0;}
