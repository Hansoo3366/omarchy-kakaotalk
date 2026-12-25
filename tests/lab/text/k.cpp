#include <windows.h>
#include <richedit.h>
#include <stdio.h>
#include <string>
#include <initializer_list>
typedef std::wstring S;static HWND h;static int fails;
static S get(){wchar_t o[4000];int n=GetWindowTextW(h,o,4000);S r;for(int i=0;i<n;i++)if(o[i]!='\n')r+=o[i];return r;}
static int caret(){DWORD a=0,b=0;SendMessageW(h,EM_GETSEL,(WPARAM)&a,(LPARAM)&b);return b;}
static void key(int k){SendMessageW(h,WM_KEYDOWN,k,0);if(k==VK_BACK)SendMessageW(h,WM_CHAR,8,0);}
static void ck(const char*n,bool ok){printf("%s %s\n",ok?"ok  ":"FAIL",n);fails+=!ok;}
static bool half(const S&s){for(size_t i=0;i<s.size();i++){bool hi=s[i]>=0xd800&&s[i]<0xdc00,lo=s[i]>=0xdc00&&s[i]<0xe000;if(hi){if(i+1>=s.size()||s[i+1]<0xdc00||s[i+1]>0xdfff)return true;i++;}else if(lo)return true;}return false;}
int main(){LoadLibraryW(L"msftedit.dll");LoadLibraryW(L"riched20.dll");const wchar_t*cl[]={L"RICHEDIT50W",L"RichEdit20W"};for(int c=0;c<2;c++){h=CreateWindowExW(0,cl[c],L"",WS_POPUP|ES_MULTILINE,0,0,200,100,0,0,0,0);SendMessageW(h,WM_SETFONT,(WPARAM)CreateFontW(-14,0,0,0,400,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"맑은 고딕"),0);
  SetWindowTextW(h,L"가나");SendMessageW(h,EM_SETSEL,2,2);key(VK_BACK);ck("plain backspace",get()==L"가");
  SetWindowTextW(h,L"가\r\n나");SendMessageW(h,EM_SETSEL,2,2);key(VK_BACK);ck("join lines",get()==L"가나");
  SetWindowTextW(h,L"😀\r\n👍");SendMessageW(h,EM_SETSEL,3,3);key(VK_BACK);ck("join lines between emoji",get()==L"😀👍");
  SetWindowTextW(h,L"😀\r\n👍");SendMessageW(h,EM_SETSEL,2,2);key(VK_DELETE);ck("delete line break",get()==L"😀👍");
  SetWindowTextW(h,L"😀👍a");SendMessageW(h,EM_SETSEL,0,0);key(VK_DELETE);ck("delete emoji",get()==L"👍a");
  SetWindowTextW(h,L"");key(VK_BACK);key(VK_DELETE);ck("empty",get()==L"");
  SetWindowTextW(h,L"😀");SendMessageW(h,EM_SETSEL,2,2);key(VK_BACK);SendMessageW(h,EM_UNDO,0,0);ck("undo",get()==L"😀");
  SetWindowTextW(h,L"가😀나👨‍👩‍👧다");int bad=0;for(int x=0;x<150;x++){SendMessageW(h,WM_LBUTTONDOWN,MK_LBUTTON,MAKELPARAM(x,8));SendMessageW(h,WM_LBUTTONUP,0,MAKELPARAM(x,8));DWORD aa,bb;SendMessageW(h,EM_GETSEL,(WPARAM)&aa,(LPARAM)&bb);if(aa!=bb)continue;int p=bb;if(!(p==0||p==1||p==3||p==4||p==12||p==13)){bad++;if(bad<8)printf("  x=%d -> %d\n",x,p);}}ck("click never lands inside an emoji",!bad);
  {POINTL q={0,8};int b2=0,last=-1;for(int x=0;x<150;x++){q.x=x;int p=SendMessageW(h,EM_CHARFROMPOS,0,(LPARAM)&q);if(p!=last)printf(" [%d:%d]",x,p);last=p;}puts("");}srand(3);int hb=0;const wchar_t*in[]={L"가",L"😀",L"👨‍👩‍👧",L"❤️",L" ",L"\r\n",L"🇰🇷",L"a",L"👍🏽"};SetWindowTextW(h,L"");for(int i=0;i<20000;i++){int r=rand()%16;S bf=get();int bc=caret();DWORD a0,b0;SendMessageW(h,EM_GETSEL,(WPARAM)&a0,(LPARAM)&b0);static int hist[8];memmove(hist,hist+1,28);hist[7]=r;if(r<9)SendMessageW(h,EM_REPLACESEL,1,(LPARAM)in[r]);else key(r==9||r==10?VK_BACK:r==11?VK_DELETE:r==12?VK_LEFT:r==13?VK_RIGHT:r==14?VK_UP:VK_DOWN);if(i%400==399)SetWindowTextW(h,L"");if(half(get())){if(!hb){S z=get();printf("  sel %lu-%lu hist",a0,b0);for(int q:hist)printf(" %d",q);printf(" before caret %d len %d:",bc,(int)bf.size());for(int q=bc-14;q<bc+6;q++)if(q>=0&&q<(int)bf.size())printf("%s%04x",q==bc?" | ":" ",bf[q]);puts("");printf("  first at %d op %d caret %d:",i,r,caret());for(size_t q=bc>14?bc-14:0;q<z.size()&&q<bc+6;q++)printf(" %04x",z[q]);puts("");}hb++;}}printf("%s 20000 random edits, broken text %d\n",hb?"FAIL":"ok  ",hb);
  DestroyWindow(h);}printf("fails %d\n",fails);return 0;}
