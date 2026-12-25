// f.exe out.bgra : text samples via GDI; f.exe tofu < codepoints : which characters have no glyph even with font linking
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static HFONT F(int px,int q,int w){return CreateFontW(-px,0,0,0,w,0,0,0,DEFAULT_CHARSET,0,0,q,0,L"\xB9D1\xC740 \xACE0\xB515");}
int main(int c,char**v){int W=640,H=460;HDC d=CreateCompatibleDC(0);BITMAPINFO b={{40,W,-H,1,32,0}};unsigned char*p;HBITMAP z=CreateDIBSection(d,&b,0,(void**)&p,0,0);SelectObject(d,z);SetBkMode(d,TRANSPARENT);
 if(!strcmp(v[1],"tofu")){HFONT f=F(24,ANTIALIASED_QUALITY,400);SelectObject(d,f);RECT r={0,0,64,64};unsigned char*ref=malloc(64*64);wchar_t un[3]={0xE123,0};
  #define DR(s) do{FillRect(d,&r,GetStockObject(WHITE_BRUSH));ExtTextOutW(d,8,8,0,0,s,lstrlenW(s),0);GdiFlush();}while(0)
  DR(un);for(int y=0;y<64;y++)for(int x=0;x<64;x++)ref[y*64+x]=p[(y*W+x)*4];
  char l[200];while(fgets(l,200,stdin)){wchar_t s[32];int n=0;char*t=strtok(l," \r\n");char id[200]="";while(t){unsigned u=strtoul(t,0,16);strcat(id,t);strcat(id," ");if(u>0xffff){u-=0x10000;s[n++]=0xD800+(u>>10);s[n++]=0xDC00+(u&0x3ff);}else s[n++]=u;t=strtok(0," \r\n");}s[n]=0;if(!n)continue;DR(s);
   // tofu if the first glyph cell equals .notdef, or nothing drawn
   int diff=0,ink=0;for(int y=0;y<64;y++)for(int x=0;x<30;x++){int a=p[(y*W+x)*4];if(a<200)ink++;if(abs(a-ref[y*64+x])>40)diff++;}SIZE e;GetTextExtentPoint32W(d,s,n,&e);printf("%s| %s w=%ld\n",id,!ink?"EMPTY":diff<8?"TOFU":"ok",e.cx);}return 0;}
 RECT r={0,0,W,H};FillRect(d,&r,GetStockObject(WHITE_BRUSH));int y=6;int q[]={DEFAULT_QUALITY,ANTIALIASED_QUALITY,CLEARTYPE_QUALITY};
 for(int i=0;i<3;i++){for(int px=11;px<=15;px+=2){HFONT f=F(px,q[i],400);SelectObject(d,f);const wchar_t*s=L"\xC548\xB155\xD558\xC138\xC694 \xCE74\xCE74\xC624\xD1A1 \xC624\xD6C4 7:50 \xC800\xB141 \xBA54\xB274 \xBB50 \xBA39\xC744\xAE4C? KakaoTalk 123 \xD83D\xDE00\xD83D\xDC4D\x2764\xFE0F\xD83C\xDDF0\xD83C\xDDF7";TextOutW(d,8,y,s,lstrlenW(s));y+=px+12;}
  HFONT f=F(13,q[i],700);SelectObject(d,f);TextOutW(d,8,y,L"\xAD75\xC740 \xAE00\xC790 \xCE5C\xAD6C \xBAA9\xB85D Bold",20);y+=28;}
 GdiFlush();FILE*o=fopen(v[1],"wb");fwrite(p,4,W*H,o);fclose(o);return 0;}
