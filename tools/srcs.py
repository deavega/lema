"""Pembaca sumber kamus: WordNet, Wordnet Bahasa, FreeDict/WikDict"""
import re,gzip,collections,nltk,os
D=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','data','')
nltk.data.path.insert(0,D+'nl')
from nltk.corpus import wordnet as wn
from wordfreq import zipf_frequency as zf
P={'n':'n','v':'v','adj':'a','adv':'r'}
def omw():
    """offset-pos -> lema Indonesia, urut mutu"""
    T=collections.defaultdict(list)
    for f in ('msa/wn-data-ind.tab','wikt/wn-wikt-ind.tab'):
        for L in open(D+'../ref/omw/wns/'+f):
            p=L.rstrip('\n').split('\t')
            if L[0]=='#' or len(p)<3 or 'lemma' not in p[1]: continue
            w=p[2].replace('_',' ').strip()
            if w not in T[p[0]]: T[p[0]].append(w)
    return T
def freedict():
    """(kata,pos) -> [terjemahan], dan IPA"""
    t=gzip.open(D+'deb/dict-freedict-eng-ind/usr/share/dictd/freedict-eng-ind.dict.dz','rt').read()
    F=collections.defaultdict(list); X=collections.defaultdict(list); cur=None
    for L in t.split('\n'):
        m=re.match(r'^(\S.*?) (?:[/\[].*[/\]] )?<(\w+)[^>]*>$',L)
        if m: cur=(m[1],m[2]); nxt=True; continue
        m=re.match(r'^(\S.*?) [/\[].*[/\]]$',L)
        if m and len(m[1])<40: cur=(m[1],''); nxt=True; continue
        if cur and nxt and L.strip():
            for w in re.split(r', ',re.sub(r'\s\d+\.$','',L.strip())):
                if w and w not in F[cur]: F[cur].append(w)
            nxt=False
        elif re.search(r'^\s*\d+\.$',L): nxt=True
        elif re.search(r'\s\d+\.$',L): nxt=True
    return F
