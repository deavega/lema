# hitung pasangan kata per pola dari Google Books n-gram (sudah bertanda jenis kata)
import gzip,glob,sys,re,pickle,collections,nltk
nltk.data.path.insert(0,'nl')
from nltk.corpus import wordnet as wn
G='google-ngram-small-en/dist/'
C=collections.Counter()
PP={x for l in open('../app/data/irregular.txt') for x in l.split()[2].split('/') if x not in l.split()[0]}
mem={}
P={'NOUN':'n','VERB':'v','ADJ':'a','ADV':'r'}
W=re.compile(r"^[a-z]{2,}(-[a-z]+)?$")
def lem(w,p):
    k=(w,p)
    if k not in mem:
        mem[k]=None
        if W.match(w): mem[k]=wn.morphy(w,p)
        if w in('data','media'): mem[k]=w
    return mem[k]
def sp(t):
    w,_,p=t.rpartition('_')
    return (w,p) if w and p.isupper() else (t,'')
PREP=set('about above across after against along among around as at before behind between beyond by down for from in into of off on onto out over through to toward towards under up upon with within without away back together apart'.split())
pl=re.compile('s$')
for f in glob.glob(G+'2gram/[a-z].csv.gz'):
    for L in gzip.open(f,'rt'):
        g,_,c=L.rstrip('\n').rpartition(',')
        t=g.split(' ')
        if len(t)!=2: continue
        (a,p),(b,q)=sp(t[0]),sp(t[1])
        if not p or not q or not a.islower() or not b.islower(): continue
        c=int(c)
        if q in('ADP','PRT') and b in PREP and p in P:
            x=lem(a,P[p])
            if x: C[(P[p]+'p',x,b)]+=c
        elif p in P and q in P:
            k=P[p]+P[q]
            if k in('an','nn','vn','ra','rv','vr','nv','rr'):
                x=lem(a,P[p]);y=lem(b,P[q])
                if x and y:
                    if k=='nn' and a!=x: continue
                    if k=='vn' and (a in PP or re.search('(ed|ing)$',a) and a!=x): continue
                    if k=='nv':
                        if not(b.endswith('s') and b!=y): continue
                        C[('SF',y)]=b
                    C[(k,x,y)]+=c
                    if k in('an','vn') and b!=y: C[('PL',k+x,y)]+=c
for f in glob.glob(G+'3gram/[a-z].csv.gz'):
    for L in gzip.open(f,'rt'):
        if '_VERB' not in L and '_ADP' not in L: continue
        g,_,c=L.rstrip('\n').rpartition(',')
        t=g.split(' ')
        if len(t)!=3: continue
        (a,p),(b,q)=sp(t[0]),sp(t[2])
        m=t[1]
        if p=='VERB' and q=='NOUN' and m in('_DET_','_ADJ_','_PRON_') and a.islower() and b.islower():
            if m=='_ADJ_' and (a in PP or re.search('(ed|ing)$',a)): continue
            x=lem(a,'v');y=lem(b,'n')
            if x and y:
                C[('vn',x,y)]+=int(c)
                C[('D'+m,x,y)]+=int(c)
                if b!=y: C[('PL','vn'+x,y)]+=int(c)
        elif p=='VERB' and q=='NOUN' and m in('a_DET','an_DET','the_DET'):
            x=lem(a,'v');y=lem(b,'n')
            if x and y: C[('A'+m[:2].strip('_'),x,y)]+=int(c)
        elif p=='ADP' and q=='NOUN' and m in('_DET_',): pass
for L in gzip.open(G+'2gram/_.csv.gz','rt'): pass
pickle.dump(C,open('../build/colo.pkl','wb'));print(len(C))
