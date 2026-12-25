#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#include <stdio.h>
using namespace Gdiplus;
int main(int c,char**v){ULONG_PTR tk;GdiplusStartupInput in;GdiplusStartup(&tk,&in,0);int W=560,H=520;HDC d=CreateCompatibleDC(0);BITMAPINFO b={{40,W,-H,1,32,0}};void*p;HBITMAP z=CreateDIBSection(d,&b,0,&p,0,0);SelectObject(d,z);SetBkMode(d,TRANSPARENT);RECT r={0,0,W,H};FillRect(d,&r,(HBRUSH)GetStockObject(WHITE_BRUSH));
 const wchar_t*s[]={L"안녕😀📢👍 하트❤️ ✅⭐‼️🥹 끝",L"가족👨‍👩‍👧‍👦 손👍🏽 국기🇰🇷🇺🇸 숫자1️⃣ 불타는❤️‍🔥 끝",L"𝓗𝓮𝓵𝓵𝓸 𝟏𝟐 ☎️ ♥ ★ ㈜ ① →𠮷 ❤2 ⭐a 日本 Привет ไทย 끝",L"[공지] 🎉🎁 12/31까지 🙏🙇‍♀️🫶🫠 끝"};int y=4;
 for(int wt=400;wt<=700;wt+=300){HFONT f=CreateFontW(-17,0,0,0,wt,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"맑은 고딕");SelectObject(d,f);for(auto t:s){int n=lstrlenW(t);TextOutW(d,4,y,t,n);SIZE e;int dx[64],fit;GetTextExtentExPointW(d,t,n,9999,&fit,dx,&e);printf("w=%ld fit %d/%d mono %d last %d\n",e.cx,fit,n,[&]{for(int i=1;i<n;i++)if(dx[i]<dx[i-1])return 0;return 1;}(),dx[n-1]);MoveToEx(d,4+e.cx,y,0);LineTo(d,4+e.cx,y+22);y+=26;}}
 SIZE a,hi,lo;const wchar_t*g=L"😀";GetTextExtentPoint32W(d,g,2,&a);GetTextExtentPoint32W(d,g,1,&hi);GetTextExtentPoint32W(d,g+1,1,&lo);printf("pair %ld = halves %ld + %ld\n",a.cx,hi.cx,lo.cx);
 GdiFlush();{Graphics g(d);SolidBrush br(Color(255,0,0,0));Font f(L"Noto Sans CJK KR Medium",17,FontStyleRegular,UnitPixel);for(auto t:s){Status q=g.DrawString(t,-1,&f,PointF(1,y),&br);RectF bb;g.MeasureString(t,-1,&f,PointF(0,0),&bb);printf("gdip %d w=%.1f\n",q,bb.Width);y+=26;}
  Bitmap m(W,104,PixelFormat32bppARGB);{Graphics h(&m);h.Clear(Color(0,0,0,0));int yy=0;for(auto t:s){h.DrawString(t,-1,&f,PointF(1,yy),&br);yy+=26;}}g.DrawImage(&m,0,y);y+=104;}
 GdiFlush();for(auto t:s){RECT q={4,y,W,y+26};DrawTextW(d,t,-1,&q,DT_NOPREFIX|DT_END_ELLIPSIS|DT_SINGLELINE);y+=26;}
 FILE*o=fopen(v[1],"wb");fwrite(p,4,W*H,o);fclose(o);return 0;}
