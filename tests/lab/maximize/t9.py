import os
src=open(os.environ['H']+'/t8.py').read().split("\nfor mode in")[0]; exec(src)
pre=sys.argv[2]; modes=sys.argv[3].split(',')
def fl(w):
    hc('dispatch',"hl.dsp.window.float({ action='on', window = 'address:"+w['address']+"' })"); hc('dispatch',"hl.dsp.window.resize({ x=700, y=520, exact=true, window = 'address:"+w['address']+"' })"); time.sleep(.6)
def last(k): return k.new()[-1] if k.new() else None
def tail(): return open(LOG,errors='replace').read().split('\n')[-2]
for mode in modes:
    m=start(mode); 
    if pre: print("  pre:",hc("eval",pre).strip()); 0 and hc('eval',pre)
    click(m['at'][0]+100,m['at'][1]+300); time.sleep(.6); fl(v()); w=v()
    def btn(n): 
        b=v(); click(b['at'][0]+b['size'][0]-n,b['at'][1]+20); time.sleep(1.3)
    k=Mark(); btn(60); a=v(); n=len(log()); click(a['at'][0]+a['size'][0]//2,a['at'][1]+600 if a['fullscreen'] else a['at'][1]+200); ok=len(log())>n
    print(mode,'max',g(a),'| wine',tail(),'| click arrives',ok)
    subprocess.run(['grim',H+f'/m9-{mode}.png'],stderr=subprocess.DEVNULL)
    btn(60); print('   restore',g(v()),'| wine',tail()); res(mode+' restores size',v() and v()['size']==[700,520]); btn(60); print('   max2',g(v()),'| wine',tail()); foc=act(); hc('eval','kakaotalk_show()'); time.sleep(.6); hc('dispatch',"hl.dsp.focus({ window = 'address:"+v()['address']+"' })"); time.sleep(.6); print('   after focus change',g(v())); k=len(log()); b=v(); click(b['at'][0]+b['size'][0]-300,b['at'][1]+300); print('   click',tail()); res(mode+' stays filled',b['size']==[1920,1050]); btn(20); res(f'{mode} closes with x',v() is None,g(v()))
P.stdin.close()
