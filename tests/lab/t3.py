import subprocess,json,time,os,sys
H=os.environ['H']; D=os.path.dirname(os.path.abspath(__file__)); LOG=H+'/prefix/drive_c/kt.log'; SL=H+'/src.log'
def hc(*a): return subprocess.run(['hyprctl',*a],capture_output=True,text=True).stdout
def cl(): return json.loads(hc('clients','-j'))
def find(f): return next((c for c in cl() if f(c)),None)
main=lambda: find(lambda c:c['title']=='카카오톡'); src=lambda: find(lambda c:c['title']=='dragsrc' or 'folio' in c['class'].lower())
rd=lambda f:[l.strip() for l in open(f,errors='replace')] if os.path.exists(f) else []
P=subprocess.Popen([H+'/ptr','1920','1080'],stdin=subprocess.PIPE,text=True)
def p(s): P.stdin.write(s+'\n');P.stdin.flush()
def drag(a,b):
    p(f'm {a[0]} {a[1]}\ns 150\nd 272\ns 120\ng {a[0]+40} {a[1]+20} 12\ns 150\ng {b[0]} {b[1]} 50\ns 500\ng {b[0]+6} {b[1]+6} 5\ns 400\nu 272'); time.sleep(4)
T=H+'/files'; os.makedirs(T,exist_ok=True); names=['plain.txt','한글 사진 (1).png','a#b%20c&d.pdf']
paths=[T+'/'+n for n in names]
for i,q in enumerate(paths): open(q,'wb').write(b'x'*(100+i))
open(H+'/prefix/drive_c/out.png','wb').write(b'x'*77)
R=[]
def res(n,ok,i=''): R.append(ok); print(('PASS ' if ok else 'FAIL ')+n,i,flush=True)
FOLIO='folio' in sys.argv
for mode in (('ole',) if FOLIO else ('ole','wm')):
    subprocess.run([os.environ['WB']+'/wineserver','-k'],stderr=subprocess.DEVNULL); time.sleep(1)
    for f in (LOG,SL):
        if os.path.exists(f): os.remove(f)
    s=subprocess.Popen(['folio',T],stderr=subprocess.DEVNULL) if FOLIO else subprocess.Popen(['python3',D+'/dragsrc.py',SL,*paths],env={**os.environ,'GDK_BACKEND':'wayland'},stderr=subprocess.DEVNULL)
    for _ in range(40):
        time.sleep(.25)
        if src(): break
    subprocess.Popen([os.environ['WB']+'/wine',H+'/app/drop/KakaoTalk.exe',mode],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,start_new_session=True)
    for _ in range(60):
        time.sleep(.5)
        if main(): break
    time.sleep(1.5); m,g=main(),src(); print('==',mode,'main',m and (m['at'],m['size'],m['floating']),'src',g and (g['at'],g['size']))
    if not(m and g): res('start',False); continue
    a=(max(60,g['at'][0]+80),g['at'][1]+g['size'][1]//2); b=(m['at'][0]+150,m['at'][1]+300)
    if FOLIO:
        subprocess.run(['grim',H+'/folio0.png'])
        if 'at' not in sys.argv: s.terminate(); break
        i=sys.argv.index('at'); a=(int(sys.argv[i+1]),int(sys.argv[i+2])); drag(a,b); subprocess.run(['grim',H+'/folio1.png']); print(rd(LOG)); s.terminate(); break
    drag(a,b); l=rd(LOG); got=[x.split(' ',3)[2:] for x in l if ' file ' in x]
    res(mode+' drop 3 files, names and contents',[int(x[0]) for x in got]==[100,101,102] and all(x[1].replace('\\','/').endswith(n) for x,n in zip(got,names)),(l,rd(SL)))
    n=len(rd(LOG)); drag(a,b); res(mode+' second drop',len([x for x in rd(LOG)[n:] if ' file ' in x])==3,rd(LOG)[n:])
    if mode=='ole':
        n=len(rd(LOG)); k=len(rd(SL)); m=main(); drag((m['at'][0]+150,m['at'][1]+500),a); res('drag out to Wayland app',any('target drop' in x for x in rd(SL)[k:]),(rd(LOG)[n:],rd(SL)[k:]))
        p(f"m {b[0]} {b[1]}\ns 80\nd 272\ns 60\nu 272"); time.sleep(.8); res('clicks still work afterwards',rd(LOG)[-1].endswith('down'),rd(LOG)[-2:])
    if len(sys.argv)>1: subprocess.run(['grim',H+f'/{mode}.png'])
    print('source log',rd(SL)); s.terminate()
print(f'{sum(R)}/{len(R)} passed'); P.stdin.close(); subprocess.run([os.environ['WB']+'/wineserver','-k'])
