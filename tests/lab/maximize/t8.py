import os
src=open(os.environ['H']+'/t.py').read().split("for a in (sys.argv")[0].replace("/app/","/app7/"); exec(src)
def v(): return next((c for c in wins() if c['title']=='Photo'),None)
def act(): return json.loads(hc("activewindow","-j") or "{}").get("title")
def g(c): return c and (c['at'],c['size'],c['fullscreen'],c['fullscreenClient'])

for mode in ('api','mmi','pos'):
    print('==',mode); m=start(mode); print('main',g(m))
    for how in ("x",):
        click(m['at'][0]+100,m['at'][1]+300); time.sleep(.7); w=v()
        print('  ',log()[0:1] or open(LOG).read()[:60],'float',w and w['floating']); hc('dispatch',"hl.dsp.window.float({ action='on', window = 'address:"+w['address']+"' })"); hc('dispatch',"hl.dsp.window.resize({ x=700, y=520, exact=true, window = 'address:"+w['address']+"' })"); time.sleep(.6); w=v()
        if not w: print('no viewer',log()); break
        r=lambda c:(c['at'][0]+c['size'][0],c['at'][1])
        k=Mark(); a=r(w); click(a[0]-60,a[1]+20); time.sleep(1.4); b=v(); print(how,'before',g(w),'after',g(b))
        if b:
            a=r(b); subprocess.run(['grim',H+f'/max-{mode}.png'],stderr=subprocess.DEVNULL)
            if how=='x': (click(900,600),click(a[0]-20,a[1]+20),print("   hypr",g(v()),cur(),act()))
            elif how=='superw': p('k 125 1\ns 20\nk 17 1\ns 20\nk 17 0\nk 125 0')
            else: p('k 1 1\ns 20\nk 1 0')
            time.sleep(1)
        print('\n'.join('   '+l for l in open(LOG,errors='replace').read().split('\n')[k.n:-1])); res(f'{mode}: closes with {how}',v() is None,g(v()))
        if v(): 
            hc('dispatch',"hl.dsp.window.close({ window = 'address:"+v()['address']+"' })"); time.sleep(1); print('   alt+f4 by address closes it:',v() is None)
        if v(): m=start(mode)
        elif not main(): m=start(mode)
        hc('eval','kakaotalk_show()'); time.sleep(.4)
print(f'{sum(R)}/{len(R)} passed'); P.stdin.close(); subprocess.run([os.environ['WB']+'/wineserver','-k'])
