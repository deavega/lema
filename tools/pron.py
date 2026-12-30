"""Pelafalan: CMUdict + ipa-dict/espeak-ng -> IPA, cara baca ala Indonesia, fonem untuk TTS"""
import re,os,subprocess,collections
D=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','data','')
# fonem dalam: (simbol, tekanan|None)
AR=dict(AA='ɑː',AE='æ',AH='ʌ',AO='ɔː',AW='aʊ',AY='aɪ',EH='e',ER='ɜːr',EY='eɪ',IH='ɪ',IY='iː',OW='oʊ',OY='ɔɪ',UH='ʊ',UW='uː',
 B='b',CH='tʃ',D='d',DH='ð',F='f',G='ɡ',HH='h',JH='dʒ',K='k',L='l',M='m',N='n',NG='ŋ',P='p',R='r',S='s',SH='ʃ',T='t',TH='θ',V='v',W='w',Y='j',Z='z',ZH='ʒ')
VOW=sorted('ɑː æ ʌ ɔː aʊ aɪ e ɜːr ər ɜː eɪ ɪ iː i oʊ əʊ ɔɪ ʊ uː u ə ɒ eə ɪə ʊə aɪə aʊə'.split(),key=len,reverse=True); VS=set(VOW)
CMU=collections.defaultdict(list)
for L in open(D+'nl/corpora/cmudict/cmudict'):
    w,_,*p=L.split(); o=[]
    for x in p:
        if x[-1].isdigit():
            s=int(x[-1]);b=x[:-1];v=AR[b]
            if s==0: v={'AH':'ə','ER':'ər','IY':'i'}.get(b,v)
            o.append((v,s))
        else: o.append((AR[x],None))
    if o not in CMU[w.lower()]: CMU[w.lower()].append(o)
UKR={}
for L in open(D+'en_UK.txt'):
    w,p=L.rstrip('\n').split('\t'); UKR[w]=p.split(',')[0].strip().strip('/')
TOK=re.compile('|'.join(sorted(['aɪə','aʊə','eə','iə','ɪə','ʊə','aɪ','aʊ','eɪ','əʊ','oʊ','ɔɪ','iː','uː','ɑː','ɔː','ɜː','ɔːɹ','tʃ','dʒ']+list('ɪʊɛæʌɒəɐiueɔɑɚɜbdfghjklmnŋprɹsʃtθðvwzʒɡɾxʔ'),key=len,reverse=True)))
N={'ɛ':'e','ɐ':'ə','iə':'ɪə','ɹ':'r','g':'ɡ','ɾ':'t','ʔ':'t','ɔ':'ɔː','ɑ':'ɑː','ɜ':'ɜː','ɚ':'ər','u':'u','x':'k'}
def parse(s,us=False):
    o=[];st=0;i=0
    while i<len(s):
        c=s[i]
        if c in 'ˈˌ': st=1 if c=='ˈ' else 2;i+=1;continue
        m=TOK.match(s,i)
        if not m: i+=1;continue
        t=m[0];i=m.end();t=N.get(t,t)
        if us and t=='ɜː': t='ɜːr'
        if us and t=='əʊ': t='oʊ'
        if t in VS: o.append((t,st));st=0
        else: o.append((t,None))
    return o
def espeak(ws,v):
    r=subprocess.run(['espeak-ng','-q','-v',v,'--ipa'],input='\n'.join(ws)+'\n',capture_output=True,text=True).stdout.split('\n')
    return [x.strip() for x in r]
U2={'ɑː':'ɒ','oʊ':'əʊ','ɜːr':'ɜː','ər':'ə'}
def us2uk(p):
    o=[]
    for i,(x,s) in enumerate(p):
        n=p[i+1] if i+1<len(p) else None
        if x=='r' and s is None and not(n and n[1] is not None): continue
        if x=='ɑː' and n and n[0]=='r': pass
        elif x in('ɜːr','ər'):
            o.append((U2[x],s))
            if n and n[1] is not None: o.append(('r',None))
            continue
        else: x=U2.get(x,x)
        o.append((x,s))
    return o
ON=set('b d f ɡ h j k l m n p r s ʃ t θ ð v w z ʒ tʃ dʒ pl pr bl br tr dr kl kr ɡl ɡr fl fr θr sl sw sp st sk sm sn spl spr str skr skw tw kw dw pj bj tj dj kj fj mj nj vj hj stj spj skj ʃr sf ɡw'.split())
SP=(' ',None)
def words(p):
    o=[[]]
    for x in p:
        if x==SP: o.append([])
        else: o[-1].append(x)
    return o
def perkata(f,sep):
    return lambda p,*a: sep.join(f(q,*a) for q in words(p))
def syl(p):
    v=[i for i,x in enumerate(p) if x[1] is not None]
    if not v: return [p]
    cut=[0]
    for a,b in zip(v,v[1:]):
        k=a+1
        while k<b and ''.join(x[0] for x in p[k:b]) not in ON: k+=1
        cut.append(k)
    cut.append(len(p)); return [p[x:y] for x,y in zip(cut,cut[1:])]
def ipa(p):
    S=syl(p);o=''
    for s in S:
        st=next((x[1] for x in s if x[1] is not None),0)
        if len(S)>1: o+={1:'ˈ',2:'ˌ'}.get(st,'')
        o+=''.join(x[0] for x in s)
    return o
RD={'ɑː':'aa','æ':'ae','ʌ':'a','ɔː':'oo','aʊ':'au','aɪ':'ai','e':'è','ɜːr':'êêr','ər':'êr','ɜː':'êê','eɪ':'éi','ɪ':'i','iː':'ii','i':'i','oʊ':'ou','əʊ':'ou','ɔɪ':'oi','ʊ':'u','uː':'uu','u':'u','ə':'ê','ɒ':'o','eə':'èê','ɪə':'iê','ʊə':'uê','aɪə':'aiê','aʊə':'auê',
 'tʃ':'c','dʒ':'j','ʃ':'sy','ʒ':'zy','θ':'th','ð':'dh','ŋ':'ng','j':'y','ɡ':'g'}
def flap(p,i): return p[i][0]=='t' and 0<i<len(p)-1 and (p[i-1][1] is not None or p[i-1][0]=='r') and p[i+1][1]==0
def baca(p,us):
    o=[];k=0;S=syl(p);nv=len([x for x in p if x[1] is not None])
    for s in S:
        t='';st=0
        for x,a in s:
            if a: st=a
            t+='d' if us and flap(p,k) else RD.get(x,x)
            k+=1
        t=t.replace('ngk','ngk')
        o.append(t.upper() if st==1 and nv>1 else t)
    return '-'.join(o)
def tts(p,us):
    o='';M={'e':'ɛ','r':'ɹ','ɜːr':'ɜː','ər':'ɚ','ɪə':'iə'}
    for i,(x,a) in enumerate(p):
        if a==1 : o+='ˈ'
        elif a==2: o+='ˌ'
        if us and flap(p,i): o+='ɾ';continue
        if x=='ɜːr': o+='ɜː'+('ɹ' if i+1<len(p) and p[i+1][1] is not None else '');continue
        o+=M.get(x,x)
    if not us and o.endswith('ə') and len(p)>2 : o=o[:-1]+'ɐ'
    return o
ipa=perkata(ipa,' ');baca=perkata(baca,'  ');tts=perkata(tts,' ')
FINAL='use abuse excuse house close'.split()
SHIFT=set('record present object project produce permit conduct conflict contract contrast export import increase decrease insult protest rebel refund reject subject suspect transfer upset desert digest escort extract perfect progress survey transport convert refill update upgrade discount exploit compound combine console converse defect impact implant incline intern invite overlap recall recount refuse retail segment address addict attribute content entrance research import torment convict compress construct finance detail'.split())
def stress(p): 
    v=[x[1] for x in p if x[1] is not None]; return v.index(1) if 1 in v else 0
MAN={'advertisement':[('','AE2 D V ER0 T AY1 Z M AH0 N T')],'live':[('v','L IH1 V'),('a','L AY1 V')],'lead':[('v','L IY1 D'),('n (timbel)','L EH1 D')],'wind':[('n','W IH1 N D'),('v','W AY1 N D')],'tear':[('n','T IH1 R'),('v','T EH1 R')],'minute':[('n','M IH1 N AH0 T'),('a','M AY0 N UW1 T')],'row':[('','R OW1')],'read':[('','R IY1 D'),('lampau','R EH1 D')],'bow':[('n (busur)','B OW1'),('v','B AW1')]}
def arp(s):
    o=[]
    for x in s.split():
        if x[-1].isdigit(): b=x[:-1];k=int(x[-1]);v=AR[b]; v={'AH':'ə','ER':'ər','IY':'i'}.get(b,v) if k==0 else v; o.append((v,k))
        else: o.append((AR[x],None))
    return o
def us_all(ws):
    """kata -> [(label, fonem)]"""
    R={};need=[]
    for w in ws:
        if w in MAN: R[w]=[(l,arp(s)) for l,s in MAN[w]];continue
        parts=re.split('[ -]',w)
        if len(parts)==1 and w in CMU:
            v=CMU[w]
            if w in FINAL and len(v)>1:
                a=[x for x in v if x[-1][0]=='s'];b=[x for x in v if x[-1][0]=='z']
                if a and b: R[w]=[('a' if w=='close' else 'n',a[0]),('v',b[0])];continue
            if w.endswith('ate') and len(v)>1:
                b=[x for x in v if x[-2][0]=='eɪ'];a=[x for x in v if x[-2][0] in('ə','ɪ')]
                if a and b: R[w]=[('n, a',a[0]),('v',b[0])];continue
            if w in SHIFT and len(v)>1:
                a=[x for x in v if stress(x)==0];b=[x for x in v if stress(x)>0]
                if a and b: R[w]=[('n' if w not in('perfect','present','content') or w=='content' else 'n, a',a[0]),('v' if w!='content' else 'a',b[0])];continue
            R[w]=[('',v[0])]
        else: need+=parts if len(parts)>1 else [w]
    need=[x for x in dict.fromkeys(need) if x not in R and x]
    for w in need:
        if w in CMU and w not in R: R[w]=[('',CMU[w][0])]
    need=[x for x in need if x not in R]
    for w,s in zip(need,espeak(need,'en-us')): R[w]=[('',parse(s,True))]
    return gab(ws,R)
def gab(ws,R):
    for w in ws:
        if w in R: continue
        p=[]
        for x in re.split('[ -]',w):
            if x: p+=([SP] if p else [])+R[x][-1 if x in('live','close','use') else 0][1]
        R[w]=[('',p)]
    return R
def uk_all(ws,US):
    R={};need=[];ws0=ws;ws=list(dict.fromkeys(x for w in ws for x in re.split('[ -]',w) if x))
    for w in ws:
        if len(US.get(w,''))>1: R[w]=[(l,us2uk(p)) for l,p in US[w]]
        elif w in UKR: R[w]=[('',parse(UKR[w]))]
        else: need.append(w)
    for w,s in zip(need,espeak(need,'en-gb')): R[w]=[('',parse(s))]
    return gab(ws0,R)
if __name__=='__main__':
    ws='research schedule water comfortable determine record present live estimate use close teacher beautiful give up interest rate thought world girl language usually the policy squirrel volatile sovereignty queue debt colonel tomato advertisement vegetable three measure'.split()+['give up','interest rate','well-known']
    U=us_all(ws);K=uk_all(ws,U)
    for w in ws: print(w,'| UK',[(l,ipa(p),baca(p,0),tts(p,0)) for l,p in K[w]],'| US',[(l,ipa(p),baca(p,1),tts(p,1)) for l,p in U[w]])
