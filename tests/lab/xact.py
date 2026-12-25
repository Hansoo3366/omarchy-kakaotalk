# Sends _NET_ACTIVE_WINDOW for Wine's 160x20 desktop shell window, as Wine does when KakaoTalk hides.
import ctypes as C,sys,time
x=C.CDLL('libX11.so.6');W=C.c_ulong;x.XOpenDisplay.restype=C.c_void_p;d=C.c_void_p(x.XOpenDisplay(None))
x.XDefaultRootWindow.restype=W;x.XInternAtom.restype=W;root=x.XDefaultRootWindow(d);r=W();pa=W();ch=C.POINTER(W)();n=C.c_uint()
x.XQueryTree(d,W(root),C.byref(r),C.byref(pa),C.byref(ch),C.byref(n));shell=None
for i in range(n.value):
    g=W();a=C.c_int();b=C.c_int();w=C.c_uint();h=C.c_uint();bw=C.c_uint();dp=C.c_uint()
    if x.XGetGeometry(d,W(ch[i]),C.byref(g),C.byref(a),C.byref(b),C.byref(w),C.byref(h),C.byref(bw),C.byref(dp)) and (w.value,h.value)==(160,20): shell=ch[i]
class CM(C.Structure): _fields_=[('type',C.c_int),('serial',W),('send',C.c_int),('d',C.c_void_p),('w',W),('mt',W),('fmt',C.c_int),('l',C.c_long*5)]
class EV(C.Union): _fields_=[('c',CM),('pad',C.c_long*24)]
def go():
    e=EV();e.c.type=33;e.c.send=1;e.c.d=d;e.c.w=shell;e.c.mt=x.XInternAtom(d,b'_NET_ACTIVE_WINDOW',0);e.c.fmt=32;e.c.l[0]=1
    x.XSendEvent(d,W(root),0,C.c_long((1<<19)|(1<<20)),C.byref(e));x.XFlush(d)
print('shell',shell,flush=True); sys.stdin.readline()
if shell:
    for _ in range(10): go(); time.sleep(.02)
