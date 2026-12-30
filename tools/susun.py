"""Susun kamus.dat (tanpa huruf/ikon)"""
import sys,os,re,pickle,collections,math,struct
from srcs import *
import pron
B=os.path.join(D,'..','build','')
G,core=pickle.load(open(B+'gloss.pkl','rb')); C=pickle.load(open(B+'colo.pkl','rb'))
BAD=set(open('../data/buang.txt').read().split())|set('sod bugger screwing bollocks tit cunt sexual intercourse'.split())-{'sexual'}
W=sorted(G); IDX={w:i for i,w in enumerate(W)}
# ---------- pelafalan ----------
US=pron.us_all(W); UK=pron.uk_all(W,US)
# ---------- kolokasi ----------
STOP=set('such more most other own same many much first last next few several only new good great little big old whole different various certain particular entire very main real full true second third one two three due able unable extra former latter early late long able sure well less least enough former like then'.split())
SR=set('not also more most so too only even just then now very as still already however thus therefore often always never here there up down out back over away on off in ever again n\'t yet far much well how else rather almost instead all less least about around ago once maybe perhaps later soon together forward along ahead apart otherwise hence no'.split())
SV=set('be do let go come'.split())
OB=set('way thing one time year people part lot kind sort bit use number day man other something example case order addition fact set who all more place'.split())
M1=collections.Counter();M2=collections.Counter()
for k,c in C.items():
    if len(k[0])==2 and k[0].islower() and len(k)==3: M1[k[0],k[1]]+=c;M2[k[0],k[2]]+=c
def ld(k,c): return 14+math.log2(2*c/(M1[k[0],k[1]]+M2[k[0],k[2]]))
L1=collections.defaultdict(list);L2=collections.defaultdict(list)
MINC=dict(an=2200,vn=1500,ra=1500,rv=2000,vr=2000,nv=1000,nn=2500,np=6000,vp=6000,ap=3000)
PRP=collections.Counter();PT=collections.Counter()
for k,c in C.items():
    if k[0] in('np','vp','ap'): PRP[k[0],k[2]]+=c;PT[k[0]]+=c
for k,c in C.items():
    t=k[0]
    if t not in MINC or c<MINC[t]: continue
    a,b=k[1],k[2]
    if t=='an' and (a in STOP or b in('one','thing','lot') and a in STOP): continue
    if t in('ra','rv','vr') and (a in SR or b in SR): continue
    if t=='vn' and (a in SV or b in('way','one') and False): continue
    if t=='nv' and b in('be','have','do','will','can','may'): continue
    if t in('vr',) and a in('be','have','do'): continue
    if t=='ra' and b in('own',): continue
    if a in BAD or b in BAD: continue
    s=ld(k,c)
    if t in('np','vp','ap'): 
        sh=c/M1[t,a]
        lift=sh/(PRP[t,b]/PT[t])
        if sh<.06 or lift<1.25 or b=='by' or (b in('as','of') and lift<2): continue
        L1[t,a].append((sh*math.sqrt(lift),c,b)); continue
    L1[t,a].append((s+math.log10(c)*.9,c,b)); L2[t,b].append((s+math.log10(c)*.9,c,a))
EXC={}
for l in open(D+'nl/corpora/wordnet/noun.exc'):
    f,b=l.split()[:2]
    if zf(f,'en')>2.3: EXC.setdefault(b,f)
EXC.update(person='people',child='children',datum='data')
def plural(n):
    if n in EXC: return EXC[n]
    if re.search('(s|x|z|ch|sh)$',n): return n+'es'
    if re.search('[^aeiou]y$',n): return n[:-1]+'ies'
    return n+'s'
def vn(v,n):
    t=C['vn',v,n]; d=C['D_DET_',v,n]; pl=C['PL','vn'+v,n]/t; N_=plural(n) if pl>.6 else n
    bare=max(0,1-d/t-pl); N_=n
    if pl>=d/t and pl>=bare*.5: N_=plural(n)
    elif d/t>bare*.5:
        a=C['Aa',v,n]+C['Aan',v,n]; th=C['Ath',v,n]
        return f"{v} {('an' if n[0] in 'aeio' or n in('hour','honor','honour') else 'a') if a>=th else 'the'} {n}"
    return f'{v} {N_}'
def an(a,n): return f"{a} {plural(n) if C['PL','an'+a,n]/C['an',a,n]>.75 else n}"
def top(L,n,mn=None): return sorted(L,reverse=True)[:n]
def kolo(w):
    o=[]; ps={p for p,_ in G[w]}; od=[p for p,_ in G[w]]
    def add(code,items):
        s=[];seen=set()
        for ph,x in items:
            if ph not in seen: seen.add(ph); s.append(ph+'|'+x)
        if len(s)>=1: o.append('C'+code+'\t'+';'.join(s))
    if 'n' in ps:
        add('1',[(an(a,w),a) for _,_,a in top(L2['an',w],10)])
        add('2',[(vn(a,w),a) for _,_,a in top(L2['vn',w],10)])
        add('3',[(f"{w} {C['SF',b]}",b) for _,_,b in top(L1['nv',w],6)])
        add('4',[(f'{w} {b}',b) for _,_,b in top(L1['nn',w],8)])
        add('5',[(f'{a} {w}',a) for _,_,a in top(L2['nn',w],8)])
        add('6',[(f'{w} {b}',b) for _,_,b in top(L1['np',w],4)])
    if 'v' in ps:
        add('7',[(vn(w,b),b) for _,_,b in top([x for x in L1['vn',w] if x[2] not in OB],10)])
        x=[(s,c,f'{a} {w}',a) for s,c,a in L2['rv',w]]+[(s,c,f'{w} {b}',b) for s,c,b in L1['vr',w]]
        best={}
        for s,c,ph,a in x:
            if a not in best or best[a][0]<s: best[a]=(s,c,ph,a)
        add('8',[(ph,a) for _,_,ph,a in top(best.values(),8)])
        add('9',[(f'{w} {b}',b) for _,_,b in top(L1['vp',w],6)])
    if 'a' in ps:
        add('A',[(an(w,b),b) for _,_,b in top([x for x in L1['an',w] if x[2] not in('way','one','thing')],10)] if w not in STOP or w in('good','great','big','new','old','long','early','late','full','true','real') else [])
        add('B',[(f'{a} {w}',a) for _,_,a in top(L2['ra',w],8)])
        add('C',[(f'{w} {b}',b) for _,_,b in top(L1['ap',w],4)])
    if 'r' in ps and w not in SR:
        add('D',[(f'{w} {b}',b) for _,_,b in top(L1['ra',w],8)])
        x=[(s,c,f'{w} {b}',b) for s,c,b in L1['rv',w]]+[(s,c,f'{a} {w}',a) for s,c,a in L2['vr',w]]
        best={}
        for s,c,ph,a in x:
            if a not in best or best[a][0]<s: best[a]=(s,c,ph,a)
        add('E',[(ph,a) for _,_,ph,a in top(best.values(),8)])
    pj=lambda c:'n' if c<='6' else 'v' if c<='9' else 'a' if c<='C' else 'r'
    o.sort(key=lambda x:od.index(pj(x[1])))
    return o
# ---------- bentuk tak beraturan ----------
IR={}
ALIAS={}
for l in open('../data/irregular.txt'):
    a,b,c=l.split(); IR[a]=(b,c)
    for f in (b+'/'+c).split('/'):
        if f not in G: ALIAS.setdefault(f,a)
ADJ={'good':('better','best'),'bad':('worse','worst'),'far':('farther/further','farthest/furthest'),'little':('less','least'),'many':('more','most'),'much':('more','most')}
for a,t in ADJ.items():
    for f in '/'.join(t).split('/'):
        if f not in G: ALIAS.setdefault(f,a)
for b,f in EXC.items():
    if b in G and f not in G and f!=b and re.match('^[a-z]+$',f): ALIAS.setdefault(f,b)
ALIAS.update({k:v for k,v in dict(am='be',**{'is':'be'},are='be',was='be',were='be',has='have',did='do').items() if k not in G})
# ---------- arti & tesaurus ----------
def cut(s,n):
    s=re.sub(r'(\s*;)+\s*(- [A-Z].*)?$','',re.sub(r'(; )+- [A-Z].*$','',s)); s=re.sub(r'\s+',' ',s).strip()
    if len(s)<=n: return s
    k=s[:n].rfind(' '); return s[:k].rstrip(',;: ')+'…'
def clean(l): return l.replace('_',' ')
PART=set('up down in out on off over away back through about along for with into after to'.split())
def oklem(x,w):
    if ' ' in x and x not in G and not(len(x.split())==2 and x.split()[1] in PART and x.split()[0] in G): return False
    return x.lower()!=w and re.match(r"^[a-z][a-z' -]+$",x) and x not in BAD and zf(x,'en')>=1.9
RK={}
def rank(x,s):   # urutan makna synset s bagi lema x: 0 = makna utamanya
    k=(x,s.name())
    if k not in RK:
        L=wn.synsets(x.replace(' ','_'),'a' if s.pos() in 'as' else s.pos()); RK[k]=L.index(s) if s in L else 9
    return RK[k]
def urut(L,mx): return [x for _,x in sorted(((r>1,r>3,-zf(x,'en')),x) for x,r in L if r<=mx)]
TK={}
for l in open('../data/tesaurus.txt'):
    a,t=l.strip().split('|'); t,_,an_=t.partition('/'); q=None; g=[]
    for seg in t.split(';'):
        m=re.match('([nvar]) (.*)',seg)
        if m: g.append([m[1],m[2],'']) 
        else: g.append([g[-1][0],seg,''])
    g[0][2]=an_
    TK[a]=[(p,x,y) for p,x,y in g]
def senses(w):
    D_=[];S_=[f'S{p}\tpilihan utama\t{x}\t{y}\t' for p,x,y in TK.get(w,[])]; k=w.replace(' ','_'); ps=[p for p,_ in G[w] if p!='x']
    allp=[]
    for p in ps+[q for q in 'nvar' if q not in ps]:
        r=[]
        for s in wn.synsets(k,p):
            l=next((l for l in s.lemmas() if l.name()==k),None)
            if l: r.append((s,l,l.count()))
        if not r: continue
        if p not in ps and sum(x[2] for x in r)<8: continue
        if p in ps: allp.append((p,r))
    mx=4 if len(allp)<=2 else 3
    for p,r in allp:
        tot=sum(x[2] for x in r); n=0
        for i,(s,l,c) in enumerate(r):
            if n>=mx or (i>=2 and tot>20 and c<tot*.02) or (i>=2 and c==0 and tot>5): continue
            d=s.definition()
            if any(b in re.findall('[a-z]+',(d+' '.join(s.examples())).lower()) for b in BAD): continue
            n+=1
            ex=next((e for e in s.examples() if re.search(r'\b'+re.escape(w[:max(3,len(w)-2)]),e.lower())),'')
            D_.append(f"D{p}\t{cut(d,150)}\t{cut(ex,110)}")
            syn=[clean(x.name()) for x in s.lemmas()]; syn=urut([(x,rank(x,s)) for x in dict.fromkeys(syn) if oklem(x,w)],9)
            if p=='a' and len(syn)<5:
                sm=[]
                for t in s.similar_tos():
                    for x in t.lemmas()[:3]:
                        x=clean(x.name())
                        if oklem(x,w) and x not in syn and zf(x,'en')>=2.9 and x.count('-')<2 and rank(x,t)<=(0 if s.pos()=='a' else 1): sm.append((x,0))
                syn+=urut(dict(sm).items(),1)
            ant=[clean(a.name()) for x in s.lemmas() for a in x.antonyms()]
            if not ant and s.pos()=='s':
                ant=[clean(a.name()) for t in s.similar_tos() for x in t.lemmas() for a in x.antonyms()]
            ant=[a for a in dict.fromkeys(ant) if oklem(a,w)][:5]
            gen=[]
            if not syn and p in 'nv':
                for h in s.hypernyms()[:1]:
                    if h.min_depth()>3 or p=='v': gen=[clean(x.name()) for x in h.lemmas() if oklem(clean(x.name()),w) and zf(clean(x.name()),'en')>2.8][:4]
            if syn or ant or gen:
                S_.append(f"S{p}\t{cut(d,70)}\t{','.join(syn[:9])}\t{','.join(ant)}\t{','.join(gen)}")
    return D_,S_
def forms(w):
    o=[]
    ps=[p for p,_ in G[w]]
    if w in IR: o.append('F'+' – '.join((w,)+IR[w]).replace('/',' / '))
    if w in ADJ: o.append('F'+' – '.join((w,)+ADJ[w]).replace('/',' / '))
    if 'n' in ps and w in EXC and EXC[w]!=w: o.append('F'+'jamak: '+EXC[w])
    return o
def lvl(w):
    z=zf(w,'en'); return 5 if z>=5 else 4 if z>=4.3 else 3 if z>=3.6 else 2 if z>=2.8 else 1
def flag(w): return 1 if w in core else 0
AW=sorted(set(W)|set(ALIAS)); REC=[];BR=[]; EXTRA=[]   # lafal kedua (mis. record kata kerja): id suara sesudah semua lema
stat=collections.Counter()
for w in AW:
    if w not in G:
        b=ALIAS[w]; REC.append('@'+b); BR.append('→ '+b); stat['alias']+=1; continue
    r=[f'K{flag(w)}{lvl(w)}']
    for (T_,P_,us) in (('U',UK,0),('M',US,1)):
        for vi,(l,p) in enumerate(P_[w]):
            x=''
            if vi:
                if (w,vi) not in EXTRA: EXTRA.append((w,vi))
                x=f'\t{len(AW)+EXTRA.index((w,vi))}'
            r.append(f'{T_}{l}\t{pron.ipa(p)}\t{pron.baca(p,us)}{x}')
    r+=forms(w)
    r+=[f'T{p}\t{g}' for p,g in G[w]]
    d,s=senses(w); k=kolo(w) if ' ' not in w else []
    r+=d+s+k
    stat['def']+=bool(d);stat['syn']+=bool(s);stat['kol']+=bool(k);stat['nk']+=sum(x.count(';')+1 for x in k)
    REC.append('\n'.join(r)); BR.append(('' if flag(w) else '≈ ')+'; '.join(g for _,g in G[w]))
print(len(AW),stat)
# ---------- Indonesia -> Inggris ----------
ID=collections.defaultdict(list)
for w in W:
    for pi,(p,g) in enumerate(G[w]):
        for j,x in enumerate(re.split('[,;] ',g)):
            x=re.sub(r'\([^)]*\)','',x).strip().lower(); x=re.sub(r'\s+',' ',x)
            if len(x)<2 or not re.match(r"^[a-z][a-z' -]*$",x) or len(x.split())>4: continue
            sc=zf(w,'en')*.55-j*.8-pi*.6+(2.2 if w in core else 0)-(.8 if ' ' in w else 0)
            ID[x].append((sc,w,p,g))
# bentuk dasar: "meninggalkan" juga ditemukan lewat awalan pencarian; cukup urut abjad
IW=sorted(ID);IR_=[];IB=[]
for x in IW:
    v=sorted(ID[x],key=lambda t:-t[0]); seen=set();o=[]
    for sc,w,p,g in v:
        if w in seen: continue
        seen.add(w); o.append(f'W{w}\t{p}\t{g}')
    IR_.append('\n'.join(o[:20])); IB.append(', '.join(list(dict.fromkeys(w for _,w,_,_ in v))[:6]))
print('indeks Indonesia',len(IW))
def blob(L):
    off=[0];b=b''
    out=[]
    for s in L:
        e=s.encode()+b'\0'; out.append(e); off.append(off[-1]+len(e))
    return struct.pack(f'<{len(off)}I',*off),b''.join(out)
def pool(ws):
    p=b'';o=[]
    out=[];n=0
    for i,w in enumerate(ws):
        if i%16==0: o.append(n)
        e=w.encode()+b'\0'; out.append(e); n+=len(e)
    return struct.pack(f'<{len(o)}I',*o),b''.join(out)
S=[]
for tag,ws,rec,br in (('E',AW,REC,BR),('I',IW,IR_,IB)):
    a,b=pool(ws); S+=[(tag+'SOF',a),(tag+'STR',b)]
    a,b=blob(br); S+=[(tag+'BOF',a),(tag+'BRF',b)]
    a,b=blob(rec); S+=[(tag+'ROF',a),(tag+'REC',b)]
pickle.dump((S,len(AW),len(IW)),open(B+'isi.pkl','wb'))
pickle.dump({'AW':AW,'US':US,'UK':UK,'EXTRA':EXTRA,'REC':dict(zip(AW,REC))},open(B+'pron.pkl','wb'))
print({t:len(b)//1024 for t,b in S},'rekaman terbesar',max(len(r.encode()) for r in REC+IR_))
