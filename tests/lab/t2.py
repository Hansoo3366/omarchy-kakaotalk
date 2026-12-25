import os
src=open(os.environ['H']+'/t.py').read().split("for a in (sys.argv")[0]; exec(src)
import ctypes as C
CODE=dict(h=35,e=18,l=38,o=24,a=30,k=37,w=17,logo=125,shift=42)
def key(*names):
    for n in names: p(f'k {CODE[n]} 1\ns 20')
    for n in reversed(names): p(f'k {CODE[n]} 0\ns 20')
    time.sleep(.5)
def act(): 
    j=json.loads(hc('activewindow','-j') or '{}'); return (j.get('class'),j.get('title'))
def xcur():
    r=subprocess.run(['python3','-I','-c','''
import ctypes as C
x=C.CDLL('libX11.so.6');f=C.CDLL('libXfixes.so.3')
class I(C.Structure): _fields_=[('x',C.c_short),('y',C.c_short),('w',C.c_ushort),('h',C.c_ushort),('xh',C.c_ushort),('yh',C.c_ushort),('ser',C.c_ulong),('px',C.POINTER(C.c_ulong)),('atom',C.c_ulong),('name',C.c_char_p)]
x.XOpenDisplay.restype=C.c_void_p;f.XFixesGetCursorImage.restype=C.POINTER(I);f.XFixesGetCursorImage.argtypes=[C.c_void_p]
i=f.XFixesGetCursorImage(x.XOpenDisplay(None)).contents
print(i.w,i.h,i.xh,i.yh,hash(tuple(i.px[k]&0xffffffff for k in range(i.w*i.h))))'''],capture_output=True,text=True); return r.stdout.strip() or r.stderr[-200:]
m=start('toast'); x,y=m['at'];w,h=m['size']; T0=time.time()
term=subprocess.Popen(['foot','-c','/dev/null','sh','-c','cat > $H/typed.txt'],stderr=subprocess.DEVNULL); time.sleep(2)
f=[c for c in json.loads(hc('clients','-j')) if c['class']=='foot']; print('foot',f and (f[0]['at'],f[0]['size']))
fx,fy=f[0]['at'][0]+60,f[0]['at'][1]+60
p(f'm {fx} {fy}'); time.sleep(.3); hc('dispatch',f"hl.dsp.focus({{ window = 'address:{f[0]['address']}' }})"); time.sleep(.3)
print('active before toast',act()); 
while 'toast open' not in log() and time.time()-T0<20: key('a'); time.sleep(.2)
time.sleep(.5); res('notification does not steal focus',act()[0]=='foot',act()); print([ (c['at'],c['size'],c['floating']) for c in wins()])
k=Mark(); [key(z) for z in 'hello']; ty=open(H+'/typed.txt').read() if 0 else ''; res('typing stays in other app',act()[0]=='foot' and not any('char' in z for z in k.new()),k.new()[:3])
t=[c for c in wins() if c['size'][1]==110 or c['size'][0]==300]; res('notification at native place/size',bool(t) and t[0]['at']==[1600,900] and t[0]['size']==[300,110],t and (t[0]['at'],t[0]['size']))
key('logo','shift','k'); res('Super+Shift+K brings KakaoTalk',act()==('steam_proton','카카오톡'),act())
k=Mark(); key('logo','shift','k'); time.sleep(.5); res('Super+Shift+K again hides',main() is None and 'main close request' in k.new(),k.new())
term.kill(); m=start(); x,y=m['at']; click(x+200,y+350)
p(f'm {x+200} {y+400}'); time.sleep(.5); a=xcur(); p(f'm {x+200} {y+580}'); time.sleep(.5); b=xcur(); res('hand cursor reaches screen when app asks',a!=b,(a,b))
k=Mark(); key('logo','w'); res('Super+W closes to tray',"main close request" in k.new(),k.new())
P.stdin.close(); print(f'{sum(R)}/{len(R)} passed')
