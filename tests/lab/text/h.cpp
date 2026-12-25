#include <windows.h>
#include <richedit.h>
#include <stdio.h>
#include <string>
#include <initializer_list>
static unsigned char*p;static HDC d;enum{W=900,H=48};
static unsigned long long hash(){GdiFlush();unsigned long long h=1469598103934665603ull;for(int i=0;i<W*H*4;i++)h=(h^p[i])*1099511628211ull;return h;}
int main(int c,char**v){d=CreateCompatibleDC(0);BITMAPINFO b={{40,W,-H,1,32,0}};SelectObject(d,CreateDIBSection(d,&b,0,(void**)&p,0,0));
 if(c>1){ // deterministic random strings: print one hash of all pictures and widths
  srand(11);const wchar_t pool[]={0xd83d,0xde00,0xfe0f,0x200d,0x20e3,'1',0xdb40,0xdc67,0xd83c,0xddf0,0xddf7,0x2764,0xac00,0xe07,0xdffb,0x627,0x261d,0xd83d,0xdc68,'a'};unsigned long long t=0;for(int wt=400;wt<=700;wt+=300){SelectObject(d,CreateFontW(-14,0,0,0,wt,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"맑은 고딕"));for(int k=0;k<8000;k++){wchar_t r[40];int dx[40],n=1+rand()%30;for(int i=0;i<n;i++)r[i]=pool[rand()%20];memset(p,255,W*H*4);TextOutW(d,2,2,r,n);SIZE e;int f;GetTextExtentExPointW(d,r,n,99999,&f,dx,&e);t=t*31+hash()+e.cx;for(int i=0;i<n;i++)t=t*31+dx[i];}}printf("hash %016llx\n",t);return 0;}
 LoadLibraryW(L"msftedit.dll");LoadLibraryW(L"riched20.dll");
 for(auto cls:{L"RICHEDIT50W",L"RichEdit20W",L"EDIT"}){HWND h=CreateWindowExW(0,cls,L"",WS_POPUP|ES_MULTILINE,0,0,300,60,0,0,0,0);if(!h){printf("no class\n");continue;}
  const wchar_t*tests[]={L"가😀",L"가👨‍👩‍👧",L"가❤️",L"가👍🏽",L"가🇰🇷"};for(auto t:tests){SetWindowTextW(h,t);int n=GetWindowTextLengthW(h);SendMessageW(h,EM_SETSEL,n,n);SendMessageW(h,WM_KEYDOWN,VK_BACK,0);SendMessageW(h,WM_CHAR,8,0);wchar_t o[64];int m=GetWindowTextW(h,o,64);printf("%ls: %d ->",cls,n);for(int i=0;i<m;i++)printf(" %04x",o[i]);bool bad=m&&o[m-1]>=0xd800&&o[m-1]<=0xdbff;printf("%s\n",bad?"  HALF LEFT":"");}
  SetWindowTextW(h,L"😀가");SendMessageW(h,EM_SETSEL,0,0);SendMessageW(h,WM_KEYDOWN,VK_RIGHT,0);DWORD s=0;SendMessageW(h,EM_GETSEL,(WPARAM)&s,0);printf(" right arrow over emoji -> %lu\n",s);DestroyWindow(h);}
 return 0;}
