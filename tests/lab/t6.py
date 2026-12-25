import os
src=open(os.environ['H']+'/t.py').read().split("for a in (sys.argv")[0]; exec(src); D=os.path.dirname(os.path.abspath(__file__))
def act(): return json.loads(hc('activewindow','-j') or '{}').get('class')
m=start(); f=subprocess.Popen(['foot','-c','/dev/null'],stderr=subprocess.DEVNULL); time.sleep(3)
for i in range(4):
    hc('eval','kakaotalk_show()'); time.sleep(.5)
    if not main(): subprocess.Popen([os.environ['WB']+'/wine',H+'/app/KakaoTalk.exe'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL); time.sleep(3)
    m=main(); t=(m['at'][0]+m['size'][0]-40,m['at'][1]+40); p(f'm {t[0]-60} {t[1]+80}'); glide(m['at'][0]+130,m['at'][1]+350,10); click(m['at'][0]+130,m['at'][1]+350); glide(*t,10); a=cur(); w=act()
    x=subprocess.Popen(['python3','-I',D+'/xact.py'],stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True); s=x.stdout.readline().strip()
    p('k 56 1\ns 10\nk 62 1\ns 10\nk 62 0\nk 56 0')
    for _ in range(200):
        if not main(): break
    x.stdin.write('\n'); x.stdin.flush(); time.sleep(1.5); b=cur(); res('mouse stays when Wine activates its hidden shell window',main() is None and w=='steam_proton' and s!='shell None' and abs(a[0]-b[0])<3 and abs(a[1]-b[1])<3,(s,w,main() and main()['workspace']['name'],a,b))
time.sleep(.5); res('warps back on afterwards','false' in hc('getoption','cursor:no_warps'),''); f.kill(); P.stdin.close(); print(f'{sum(R)}/{len(R)} passed')
