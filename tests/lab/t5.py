import os
src=open(os.environ['H']+'/t.py').read().split("for a in (sys.argv")[0]; exec(src)
# Closing KakaoTalk must leave the mouse where it is, whatever gets the focus next.
def act(): return json.loads(hc('activewindow','-j') or '{}').get('class')
def key(*c):
    for n in c: p(f'k {n} 1\ns 20')
    for n in reversed(c): p(f'k {n} 0\ns 20')
for n in (1,2):
    m=start(); terms=[subprocess.Popen(['foot','-c','/dev/null'],stderr=subprocess.DEVNULL) for _ in range(n)]; time.sleep(3)
    for how in ('Super+W','app hides itself','toggle'):
        hc('eval','kakaotalk_show()'); time.sleep(.5)
        if not main(): subprocess.Popen([os.environ['WB']+'/wine',H+'/app/KakaoTalk.exe'],stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL); time.sleep(3)
        m=main(); t=(m['at'][0]+m['size'][0]-40,m['at'][1]+40); p(f'm {t[0]-60} {t[1]+80}'); glide(*t,10); a=cur(); w0=act()
        if how=='toggle': hc('eval','kakaotalk_toggle()')
        elif how=='Super+W': key(125,17)
        else: key(56,62)  # Alt+F4 straight to the app, as its own X button does
        time.sleep(1.5); b=cur(); res(f'{n} other window(s), {how}: mouse stays',main() is None and w0=='steam_proton' and abs(a[0]-b[0])<3 and abs(a[1]-b[1])<3,(w0,a,b,act()))
    # warps still work for the rest of the desktop afterwards
    res('warps are back on for other apps','false' in hc('getoption','cursor:no_warps').lower() or 'int: 0' in hc('getoption','cursor:no_warps'),hc('getoption','cursor:no_warps').split('\n')[0])
    for x in terms: x.kill()
P.stdin.close(); print(f'{sum(R)}/{len(R)} passed')
