// Stand-in chat window for drag and drop. "ole": IDropTarget, "wm": WM_DROPFILES, press at y>400 drags C:\out.png out.
#define COBJMACROS
#include <windows.h>
#include <ole2.h>
#include <shlobj.h>
#include <shellapi.h>
#include <stdio.h>
static FILE*L; static HWND M;
static void lg(const char*s){fprintf(L,"%lu %s\n",GetTickCount(),s);fflush(L);}
static void files(HDROP d,const char*how){UINT n=DragQueryFileW(d,~0u,0,0);char b[2200];sprintf(b,"%s count %u",how,n);lg(b);
 for(UINT i=0;i<n;i++){wchar_t p[600];char u[1800];DragQueryFileW(d,i,p,600);WideCharToMultiByte(CP_UTF8,0,p,-1,u,1800,0,0);
  HANDLE f=CreateFileW(p,GENERIC_READ,FILE_SHARE_READ,0,OPEN_EXISTING,FILE_FLAG_BACKUP_SEMANTICS,0);long z=f==INVALID_HANDLE_VALUE?-1:(long)GetFileSize(f,0);if(f!=INVALID_HANDLE_VALUE)CloseHandle(f);sprintf(b,"file %ld %s",z,u);lg(b);}}
static HRESULT WINAPI qi(IDropTarget*t,REFIID r,void**o){if(IsEqualIID(r,&IID_IUnknown)||IsEqualIID(r,&IID_IDropTarget)){*o=t;return S_OK;}*o=0;return E_NOINTERFACE;}
static ULONG WINAPI ar(IDropTarget*t){return 2;}
static BOOL has(IDataObject*d){FORMATETC f={CF_HDROP,0,DVASPECT_CONTENT,-1,TYMED_HGLOBAL};return IDataObject_QueryGetData(d,&f)==S_OK;}
static BOOL okd;
static HRESULT WINAPI en(IDropTarget*t,IDataObject*d,DWORD k,POINTL p,DWORD*e){okd=has(d);lg(okd?"ole enter files":"ole enter nofiles");*e=okd?DROPEFFECT_COPY:0;return S_OK;}
static HRESULT WINAPI ov(IDropTarget*t,DWORD k,POINTL p,DWORD*e){*e=okd?DROPEFFECT_COPY:0;return S_OK;}
static HRESULT WINAPI lv(IDropTarget*t){lg("ole leave");return S_OK;}
static HRESULT WINAPI dr(IDropTarget*t,IDataObject*d,DWORD k,POINTL p,DWORD*e){FORMATETC f={CF_HDROP,0,DVASPECT_CONTENT,-1,TYMED_HGLOBAL};STGMEDIUM m;if(IDataObject_GetData(d,&f,&m)==S_OK){files((HDROP)m.hGlobal,"ole drop");ReleaseStgMedium(&m);}else lg("ole drop nodata");*e=DROPEFFECT_COPY;return S_OK;}
static IDropTargetVtbl vt={qi,ar,ar,en,ov,lv,dr}; static IDropTarget T={&vt};
static HRESULT WINAPI sq(IDropSource*t,REFIID r,void**o){if(IsEqualIID(r,&IID_IUnknown)||IsEqualIID(r,&IID_IDropSource)){*o=t;return S_OK;}*o=0;return E_NOINTERFACE;}
static ULONG WINAPI sa(IDropSource*t){return 2;}
static HRESULT WINAPI sc(IDropSource*t,BOOL esc,DWORD k){return esc?DRAGDROP_S_CANCEL:(k&MK_LBUTTON)?S_OK:DRAGDROP_S_DROP;}
static HRESULT WINAPI sg(IDropSource*t,DWORD e){return DRAGDROP_S_USEDEFAULTCURSORS;}
static IDropSourceVtbl sv={sq,sa,sa,sc,sg}; static IDropSource Q={&sv};
static LRESULT CALLBACK pr(HWND h,UINT m,WPARAM w,LPARAM l){switch(m){
 case WM_DROPFILES: files((HDROP)w,"wm drop");DragFinish((HDROP)w);return 0;
 case WM_LBUTTONDOWN: lg("down"); if((short)HIWORD(l)>400){PIDLIST_ABSOLUTE a=ILCreateFromPathW(L"C:\\out.png");IDataObject*d=0;IShellFolder*sf=0;PCUITEMID_CHILD ch=0;SHBindToParent(a,&IID_IShellFolder,(void**)&sf,&ch);if(sf)IShellFolder_GetUIObjectOf(sf,h,1,&ch,&IID_IDataObject,0,(void**)&d);DWORD e=0;char b[80];lg("drag out start");HRESULT r=d?DoDragDrop(d,&Q,DROPEFFECT_COPY,&e):-1;sprintf(b,"drag out end %lx effect %lu",(long)r,e);lg(b);}return 0;
 case WM_DESTROY: PostQuitMessage(0);return 0;}
 return DefWindowProcW(h,m,w,l);}
int WINAPI WinMain(HINSTANCE i,HINSTANCE p,LPSTR c,int n){OleInitialize(0);WNDCLASSW k={0};k.lpfnWndProc=pr;k.hInstance=i;k.lpszClassName=L"kt";k.hbrBackground=(HBRUSH)(COLOR_WINDOW+1);k.hCursor=LoadCursorW(0,(LPCWSTR)IDC_ARROW);RegisterClassW(&k);
 L=fopen("C:\\kt.log","w");M=CreateWindowExW(WS_EX_APPWINDOW,L"kt",L"\xCE74\xCE74\xC624\xD1A1",WS_POPUP|WS_THICKFRAME,1200,200,392,642,0,0,i,0);
 if(strstr(c,"ole"))RegisterDragDrop(M,&T);else DragAcceptFiles(M,TRUE);
 ShowWindow(M,SW_SHOW);SetForegroundWindow(M);lg("main open");MSG m;while(GetMessageW(&m,0,0,0)>0){TranslateMessage(&m);DispatchMessageW(&m);}return 0;}
