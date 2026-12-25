import subprocess,json,time,os,sys
H=os.environ['H']; LOG=H+'/prefix/drive_c/kt.log'
def hc(*a): return subprocess.run(['hyprctl',*a],capture_output=True,text=True).stdout
def wins(): return [c for c in json.loads(hc('clients','-j')) if c['class']=='steam_proton' and not c['workspace']['name'].startswith('special')]
def main(): return next((c for c in wins() if c['title']=='카카오톡'),None)
P=subprocess.Popen([H+'/ptr','1920','1080'],stdin=subprocess.PIPE,text=True)
def p(s): P.stdin.write(s+'\n');P.stdin.flush()
def click(x,y,b=272): p(f'm {x} {y}\ns 60\nd {b}\ns 50\nu {b}'); time.sleep(.5)
def glide(x,y,n=25): p(f'g {x} {y} {n}'); time.sleep(n*.022+.25)
def log(): return [l.split(' ',1)[1].strip() for l in open(LOG,errors='replace')]
class Mark:
    def __init__(s): s.n=len(log())
    def new(s): return log()[s.n:]
def start(args=''):
    subprocess.run([os.environ['WB']+'/wineserver','-k'],stderr=subprocess.DEVNULL); time.sleep(1); hc('eval','kakaotalk_show(120)') # as the launcher does
    subprocess.Popen([os.environ['WB']+'/wine',H+'/app/KakaoTalk.exe',*args.split()],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,start_new_session=True)
    for _ in range(60):
        time.sleep(.5)
        if main(): break
    time.sleep(1.5); m=main(); 
    if m and not m['floating']: hc('dispatch',f"hl.dsp.window.float({{ window = 'address:{m['address']}' }})"); time.sleep(.5)
    return main()
R=[]
def res(n,ok,info=''): R.append(ok); print(('PASS ' if ok else 'FAIL ')+n,info,flush=True)
def cur(): return tuple(int(float(v)) for v in hc('cursorpos').strip().split(','))
def suite(args):
    print('== viewer',args or 'untitled'); m=start(args)
    if not m: res('app starts',False,hc('clients')[:300]); return
    x,y=m['at']; w,h=m['size']
    k=Mark(); click(x+200,y+150); a=k.new(); res('click opens profile','profile open' in a,a)
    glide(x+215,y+165,10); glide(x+20,y+600,25); res('profile survives mouse move','profile closed' not in k.new(),k.new()[-3:])
    pr=[c for c in wins() if c['title']=='' and c['size'][0]>300]
    if not pr: 
        click(x+200,y+150); time.sleep(.2); pr=[c for c in wins() if c['title']=='' and c['size'][0]>300]
    if pr:
        q=pr[0]; k=Mark(); c0=cur(); click(q['at'][0]+100,q['at'][1]+200); res('photo click opens viewer','viewer open' in k.new(),k.new())
        t=(q['at'][0]+100,q['at'][1]+200); c1=cur(); res('no cursor jump',abs(c1[0]-t[0])<5 and abs(c1[1]-t[1])<5,(t,c1))
        f0=(hc('getoption','input:follow_mouse').split('\n')[0],hc('getoption','cursor:no_warps').split('\n')[0],[(c['title'],c['at'],c['size'],c['floating']) for c in wins()]); glide(x+w-20,y+h-30,30); f1=k.new()[-2:]; glide(1850,900,20); f2=k.new()[-2:]; glide(x+w-25,y+h-40,20); res('viewer survives mouse move','viewer closed' not in k.new(),(f0,f1,f2,k.new()[-3:]))
    else: res('photo click opens viewer',False,'no profile')
    k=Mark(); click(x+w-60,y+h-60); time.sleep(.3); v=[c for c in wins() if c['title']!='카카오톡']; res('click on main dismisses popups',not v,[c['size'] for c in v])
    k=Mark(); click(x+100,y+300,273); glide(x+130,y+320,10); glide(x+300,y+500,15); a=k.new(); res('context menu survives','menu open' in a and 'menu closed' not in a,a); click(x+w-60,y+h-60)
    k=Mark(); p(f'm {x+80} {y+400}\ns 60\nd 272'); glide(x+220,y+430,15); p('u 272'); time.sleep(.4); a=k.new(); m2=main(); res('drag inside window selects',a.count('select-drag move')>=2 and any(z.startswith('up main') for z in a) and m2['at']==[x,y],a)
    p(f'm {x+120} {y+12}\ns 80\nd 272\ns 60'); glide(x+20,y+112,20); p('u 272'); time.sleep(.5); m2=main(); res('title strip drag moves window',abs(m2['at'][0]-(x-100))<8 and abs(m2['at'][1]-(y+100))<8,(x,y,m2['at']))
    x,y=m2['at']; k=Mark(); click(x+300,y+400); a=k.new(); res('click works after drag',any(z.startswith('down main') for z in a) and any(z.startswith('up main') for z in a),a)
for a in (sys.argv[1:] or ['','titled']): suite(a)
print(f'{sum(R)}/{len(R)} passed'); P.stdin.close()
