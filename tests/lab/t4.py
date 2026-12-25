import os
src=open(os.environ['H']+'/t.py').read().split("for a in (sys.argv")[0]; exec(src)
def act():
    j=json.loads(hc('activewindow','-j') or '{}'); return (j.get('class'),j.get('title'))
def allmain(): return next((c for c in json.loads(hc('clients','-j')) if c['title']=='카카오톡'),None)
def launch(): subprocess.Popen([os.environ['WB']+'/wine',H+'/app/KakaoTalk.exe'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL,start_new_session=True)
for mode in ('msgmin','msgshow'):
    print('==',mode); m=start(mode); res('asked-for start is visible',bool(m),m and m['workspace']['name'])
    if not m: continue
    term=subprocess.Popen(['foot','-c','/dev/null'],stderr=subprocess.DEVNULL); time.sleep(3)
    hc('dispatch',f"hl.dsp.focus({{ window = 'address:{main()['address']}' }})"); time.sleep(.4)
    hc('eval','kakaotalk_toggle()'); time.sleep(1.2); res('hides',main() is None and 'main close request' in log(),log()[-2:]); f=act()
    time.sleep(9); a=allmain(); res('message does not bring it on screen','message: main shown' in log() and main() is None,a and a['workspace']['name']); res('other app keeps focus',act()[0]=='foot',(f,act()))
    hc('eval','kakaotalk_toggle()'); time.sleep(1.5)
    if not main(): launch(); time.sleep(3)
    m=main(); res('icon shows it, focused',bool(m) and m['workspace']['name']=='1' and act()==('steam_proton','카카오톡'),(m and (m['workspace']['name'],m['at'],m['size']),act()))
    if m: p(f"m {m['at'][0]+150} {m['at'][1]+300}"); glide(m['at'][0]+190,m['at'][1]+390,10); k=Mark(); click(m['at'][0]+200,m['at'][1]+400); res('and takes clicks',any(z.startswith('down main') for z in k.new()),k.new())
    time.sleep(17); hc('eval','kakaotalk_toggle()'); time.sleep(1); res('hides again',main() is None,log()[-2:]); time.sleep(6); res('second message stays off screen',main() is None and log().count('message: main shown')==2,log()[-2:])
    hc('eval','kakaotalk_show(15)'); launch(); time.sleep(3); res('app launcher shows it',bool(main()),act()); term.kill()
P.stdin.close(); print(f'{sum(R)}/{len(R)} passed')
