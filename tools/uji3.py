import sys
src=open('uji2.py').read().split("for m,k,us,ls in(")[0];exec(src)
def run(m,k,us,ls,sid,n=30,pre='ðə wˈɜːd ɪz, '):
    global CV
    if CV.get('m')!=m: CV['v']=V(m,2);CV['m']=m;CV['s']=CV['v'].s
    s0=CV['s'];v=CV['v']
    class Q:
        def run(s,o,i): return s0.run(o,{**i,'sid':np.array([sid],np.int64)} if len(s0.get_inputs())>3 else i)
    v.s=Q();ok=0;bad=[]
    for w in ws[:n]:
        a=rapikan(v(pron.tts(P[k][w][0][1],us),ls=ls,pre=pre),v.sr);h=asr(a,v.sr)
        if match(w,h): ok+=1
        else: bad.append((w,h))
    return ok,bad
CV={}
if __name__=='__main__':
    a=sys.argv[1]
    if a=='vctk':
        r=sorted(((run('en_GB-vctk-medium','UK',0,1.2,s)[0],s) for s in range(0,108,6)),reverse=True);print('vctk',r,flush=True)
        for _,s in r[:3]: print(s,run('en_GB-vctk-medium','UK',0,1.2,s,60),flush=True)
    if a=='libri':
        r=sorted(((run('en_US-libritts_r-medium','US',1,1.2,s)[0],s) for s in range(0,900,50)),reverse=True);print('libri',r,flush=True)
        for _,s in r[:3]: print(s,run('en_US-libritts_r-medium','US',1,1.2,s,60),flush=True)
