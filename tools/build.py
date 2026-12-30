"""Susun isi kamus -> ../../build/entri.pkl"""
import sys,os,re,pickle,collections,math,glob
from srcs import *
import pron
B=os.path.join(D,'..','build','');T=omw();F=freedict();C=pickle.load(open(B+'colo.pkl','rb'))
PN={'n':'n','v':'v','a':'a','r':'r','x':'x'}
# ---------- 1. terjemahan inti (kurasi) ----------
G=collections.OrderedDict()   # kata -> [(pos,'arti, arti')]
for f in sorted(glob.glob('../data/inti*.txt')):
    for L in open(f):
        L=L.strip()
        if not L: continue
        w,t=L.split('|'); G[w]=[(x.strip()[0],x.strip()[2:].strip()) for x in t.split(';')]
core=set(G)
# ---------- 2. sumber terbuka, disaring ----------
FP={'n':'n','v':'v','adj':'a','adv':'r','pron':'x','prep':'x','conj':'x','conjunction':'x','interj':'x','int':'x','num':'x','numeral':'x','det':'x','phraseologicalUnit':'x','prepositionalPhrase':'x','preposition':'x','pronoun':'x','interjection':'x','determiner':'x','':'x','proverb':'x'}
MY=set(open('../data/melayu.txt').read().split())
ENGW=re.compile(r"\b(the|of|to|a|an|in|or|and|for|with|that|person|used|from|by|on|is|as|something|someone)\b")
def okid(w):
    if not re.match(r"^[a-zA-Z][a-zA-Z '()/-]*$",w) or len(w)>34: return False
    if len(w)<3: return False
    if any(x in MY for x in w.lower().split()): return False
    return all(zf(x,'id')>=1.6 for x in re.findall('[a-z]+',w.lower()))
IDN=collections.Counter(x for k,v in T.items() for x in v)
def fd(w):
    r=collections.OrderedDict()
    for (a,p),v in F.items():
        pass
    return r
FD=collections.defaultdict(lambda:collections.OrderedDict())
for (a,p),v in F.items():
    if p in('pn','suffix','prefix','abbrev') : continue
    c=[]
    for x in v:
        x=re.sub(r'^\d+\.\s*','',x).strip()
        x=re.sub(r'\s*\d+\.$','',x)
        if not x or ENGW.search(x) or not okid(x): continue
        # kata Inggris yang bocor dari definisi
        tk=re.findall('[a-z]+',x.lower())
        if x.lower()!=a and sum(zf(y,'en')-zf(y,'id')>1 for y in tk)>=max(1,len(tk)/2): continue
        c.append(x)
    if c: FD[a].setdefault(FP.get(p,'x'),[]).extend(y for y in c[:5] if y not in FD[a].get(FP.get(p,'x'),[]))
def sen(w,p):
    k=w.replace(' ','_'); r=[]
    for i,s in enumerate(wn.synsets(k,p)):
        l=next((l for l in s.lemmas() if l.name().lower()==k),None)
        if l is None: continue
        r.append((s,l,l.count(),i))
    return r
def auto(w):
    out=[]
    for p in 'nvar':
        sc=collections.defaultdict(float); S=[t for t in sen(w,p) if t[1].name()[0].islower()]
        if w[0].islower(): pass
        for s,l,c,i in S[:4]:
            c0=T.get('%08d-%s'%(s.offset(),s.pos()),[]) or T.get('%08d-a'%s.offset(),[]) if s.pos() in 'as' else T.get('%08d-%s'%(s.offset(),s.pos()),[])
            for x in c0:
                x=x.strip()
                if not okid(x): continue
                z=min([zf(y,'id') for y in re.findall('[a-z]+',x.lower())] or [0])
                pr=0
                if p=='v': pr=.6 if re.match('(me[mnly]?|ber|ter)',x) else -.8
                if p=='n' and re.match('(mem|men|meng|meny)',x): pr=-1
                sc[x]+=(1/(1+i))*(1+math.log1p(c))*(2+pr+min(z,5)/2.5-.45*math.log2(IDN[x]+1))/ (1)
        f=FD[w].get(p,[])
        for j,x in enumerate(f): sc[x]+=6-j*.3
        r=sorted(sc.items(),key=lambda t:-t[1]); 
        if r:
            m=r[0][1]; k=[x for x,v in r if v>max(.35,m*.3)][:4] if f else [x for x,v in r if v>max(.6,m*.62)][:2]
            if k: out.append((p,', '.join(k),sum(c for _,_,c,_ in S)+ (3 if f else 0)))
    out.sort(key=lambda t:-t[2]); out=[(p,t) for p,t,_ in out]
    if 'x' in FD[w]: out.append(('x',', '.join(FD[w]['x'][:4])))
    return out
BAD=set(open('../data/buang.txt').read().split('\n'))
cand=set()
for a in FD:
    if re.match(r"^[a-z][a-z' -]*$",a) and len(a)>1: cand.add(a)
for l in wn.all_lemma_names():
    a=l.replace('_',' ')
    if re.match(r"^[a-z]{2,}$",a): cand.add(a)
for w in sorted(cand):
    if w in G or w in BAD or len(w)>26: continue
    z=zf(w,'en')
    if w not in FD and wn.synsets(w) and all(l.name()[0].isupper() for s in wn.synsets(w) for l in s.lemmas() if l.name().lower()==w): continue
    if ' ' in w or '-' in w:
        pass
    elif z<2.0 or (z<1.7 and w in FD): continue
    # bentuk infleksi biasa tidak perlu entri sendiri
    if ' ' not in w and w not in FD:
        base=[wn.morphy(w,p) for p in 'nvar']; 
        if any(b and b!=w and b in G for b in base) and sum(l.count() for s in wn.synsets(w) for l in s.lemmas() if l.name()==w)<5: continue
    a=auto(w)
    if a: G[w]=a
print('entri',len(G),'inti',len(core))
pickle.dump((G,core),open(B+'gloss.pkl','wb'))
if __name__=='__main__':
    import random; random.seed(int(sys.argv[1]) if len(sys.argv)>1 else 1)
    A=[w for w in G if w not in core]; A.sort(key=lambda w:-zf(w,'en'))
    print([ (w,G[w]) for w in A[:60]])
    for w in random.sample(A[:5000],50): print(w,G[w])
    print('----jarang')
    for w in random.sample(A[5000:],40): print(w,G[w])
