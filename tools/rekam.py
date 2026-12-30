"""rekam.py us|uk : sintesis semua kata, kata inti diperiksa pengenal ucapan (maks. 3 calon), simpan MP3 per kata"""
import sys,signal
from uji_suara import *
import lameenc
from srcs import zf
K=sys.argv[1];us=K=='us';core=pickle.load(open(R+'build/gloss.pkl','rb'))[1]
v=V('en_US-libritts_r-medium' if us else 'en_GB-cori-medium',1);s0=v.s
class Q:
    def run(s,o,i): return s0.run(o,{**i,'sid':np.array([250],np.int64)} if us else i)
v.s=Q()
PR=['ðə wˈɜːd ɪz, ','plˈiːz sˈeɪ, ','ðə wˈɜːd ɪz, '];
if not us: PR[0],PR[1]=PR[1],PR[0];PR[2]=PR[0]
def mp3(a,sr):
    e=lameenc.Encoder();e.set_bit_rate(24);e.set_in_sample_rate(sr);e.set_channels(1);e.set_quality(2);e.silence();return bytes(e.encode((a*32767).astype(np.int16).tobytes())+e.flush())
def dekat(a,b):
    import difflib;return difflib.SequenceMatcher(None,a,b).ratio()
f=R+f'build/suara_{K}.pkl';O=pickle.load(open(f,'rb')) if os.path.exists(f) else {}
ASR=1800
ws=sorted((w for w in P['AW'] if w in P['US']),key=lambda w:(w not in core,-zf(w,'en')))
VR={f'{w}#{i}':(w,i) for w,i in P['EXTRA']};ws=ws[:3000]+list(VR)+ws[3000:];t=time.time();n=0;cek=ok1=ok=0
for w in ws:
    if w in O: continue
    cekw=w in core and len(O)<ASR
    w0,vi=VR.get(w,(w,0));ph=pron.tts(P['US' if us else 'UK'][w0][min(vi,len(P['US' if us else 'UK'][w0])-1)][1],us);best=None
    for c in range(3 if cekw else 1):
        V.fr=.8 if c<2 else .65
        try:a=rapikan(v(ph,ls=1.2 if c<2 else 1.35,pre=PR[c]),v.sr)
        except Exception as e: continue
        if not cekw or len(w)<3: best=(1,a);break
        h=asr(a,v.sr).replace(' ','');q=re.sub('[^a-z]','',w);s=1 if h==q or h.startswith(q*2) else dekat(h[:len(q)+6],q)
        if best is None or s>best[0]: best=(s,a)
        if s==1: ok1+=c==0;ok+=1;break
    if w in core: cek+=1
    if best is None: continue
    O[w]=(round(best[0],2),mp3(best[1],v.sr));n+=1
    if n%500==0:
        pickle.dump(O,open(f+'.t','wb'));os.replace(f+'.t',f);print(K,len(O),len(ws),'cocok1',ok1,'cocok',ok,'/',cek,round(time.time()-t),sum(len(x[1]) for x in O.values())//1024,'K',flush=True)
pickle.dump(O,open(f+'.t','wb'));os.replace(f+'.t',f);print(K,'selesai',len(O),flush=True)
