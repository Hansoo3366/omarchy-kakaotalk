// Prints KakaoTalk's total unread count, one line per change: a number, or "?" when it
// cannot be trusted. Reads only the pointers below and four integers; it writes nothing
// and never touches message text. Offsets found on KakaoTalk 2026-12; an update may move
// them, in which case the copies stop agreeing and "?" is printed.
#include <windows.h>
#include <stdio.h>
static const unsigned P[4][5]={{0x90,0x148,0x3d0,0x58},{0x90,0x148,0x3d0,0x5c},{0x90,0x4,0x60,0x7bc,0x5c},{0x90,0x4,0x60,0x7bc,0x60}};
static const int N[4]={4,4,5,5};
static int rd(HANDLE p,unsigned a,unsigned*v){SIZE_T g=0;return a>=0x10000&&ReadProcessMemory(p,(void*)(ULONG_PTR)a,v,4,&g)&&g==4;}
static long count(void){
 HWND h=FindWindowW(L"EVA_Window_Dblclk",L"\xCE74\xCE74\xC624\xD1A1");if(!h)h=FindWindowW(L"EVA_Window_Dblclk",L"KakaoTalk");if(!h)return -2;
 DWORD pid=0;GetWindowThreadProcessId(h,&pid);unsigned root=(unsigned)(ULONG_PTR)GetPropA(h,"_CustomWindowFrame_Object");HANDLE p=OpenProcess(PROCESS_VM_READ,FALSE,pid);if(!p)return -1;
 long n[4];for(int i=0;i<4;i++){unsigned a=root,v=0;int ok=1;for(int k=0;k<N[i]&&ok;k++){ok=rd(p,a+P[i][k],&v);a=v;}n[i]=ok&&v<=99999?(long)v:-1;}
 // The first two are always there. The last two belong to the chat list, which holds
 // junk until its tab has been opened, so they count only when they agree with each other.
 long r=n[0]==n[1]?n[0]:-1;if(n[2]>0&&n[2]==n[3]&&n[2]!=r)r=-1;
 CloseHandle(p);return r;}
int main(int c,char**v){int once=c>1;long last=-9;int gone=0;
 for(;;){long n=count();if(n==-1){Sleep(200);n=count();} // a read can land in the middle of an update
  if(n==-2){if(++gone>30)return 0;}else gone=0;
  if(n<0)n=-1;if(n!=last){if(n<0)puts("?");else printf("%ld\n",n);if(fflush(stdout))return 0;last=n;}
  if(once)return 0;Sleep(2000);}}
