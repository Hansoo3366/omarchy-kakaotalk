#include <windows.h>
#include <stdio.h>
#include <string>
static double now(){LARGE_INTEGER f,a;QueryPerformanceFrequency(&f);QueryPerformanceCounter(&a);return a.QuadPart*1e3/f.QuadPart;}
int main(){HDC d=CreateCompatibleDC(0);BITMAPINFO b={{40,400,-4000,1,32,0}};void*p;SelectObject(d,CreateDIBSection(d,&b,0,&p,0,0));SelectObject(d,CreateFontW(-13,0,0,0,400,0,0,0,DEFAULT_CHARSET,0,0,0,0,L"맑은 고딕"));
 for(int n:{100,1000,5000})for(int e=0;e<2;e++){std::wstring s;while((int)s.size()<n)s+=L"안녕하세요 긴 공지 메시지입니다 확인 부탁드려요. ";s.resize(n);if(e)s+=L"😀";SIZE z;GetTextExtentPoint32W(d,s.c_str(),s.size(),&z);double t=now();for(int i=0;i<50;i++)GetTextExtentPoint32W(d,s.c_str(),s.size(),&z);double m=(now()-t)/50;t=now();RECT r={0,0,300,4000};DrawTextW(d,s.c_str(),s.size(),&r,DT_WORDBREAK|DT_NOPREFIX);printf("%d chars emoji=%d: measure %.3f ms, wrap+draw %.1f ms\n",n,e,m,now()-t);}}
