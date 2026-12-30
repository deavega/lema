from uji_suara import *
import sys
random.seed(4);from srcs import zf
ws=random.sample([w for w in P['AW'] if w in P['US'] and zf(w,'en')>3.3 and len(w)>3],60)
EQ={'compactdisk':'compactdisc','ourhand':'hourhand'}
def match(w,h):
    h=h.replace(' ','');h=EQ.get(h,h);t=re.sub('[^a-z]','',w);return h==t or (h and h.replace(t,'')=='') or h.startswith(t*2)
for m,k,us,ls in(('en_US-ljspeech-medium','US',1,1.35),('en_US-hfc_female-medium','US',1,1.2),('en_US-hfc_female-medium','US',1,1.4),('en_US-norman-medium','US',1,1.2),('en_US-libritts_r-medium','US',1,1.2),('en_GB-cori-medium','UK',0,1.35)):
    try: v=V(m,2)
    except Exception as e: print(m,e);continue
    if len(v.s.get_inputs())>3:
        s0=v.s
        class Q:
            def run(s,o,i): return s0.run(o,{**i,'sid':np.array([0],np.int64)})
        v.s=Q()
    ok=0;bad=[]
    for w in ws:
        a=rapikan(v(pron.tts(P[k][w][0][1],us),ls=ls,pre='ðə wˈɜːd ɪz, '),v.sr);h=asr(a,v.sr)
        if match(w,h): ok+=1
        else: bad.append((w,h))
    print(m,ls,ok,bad[:12],flush=True)
d=R+'dl/kokoro-en-v0_19/'
t=sherpa_onnx.OfflineTts(sherpa_onnx.OfflineTtsConfig(model=sherpa_onnx.OfflineTtsModelConfig(kokoro=sherpa_onnx.OfflineTtsKokoroModelConfig(model=d+'model.onnx',voices=d+'voices.bin',tokens=d+'tokens.txt',data_dir=d+'espeak-ng-data'),num_threads=2)))
for sid in(0,7):
    ok=0;bad=[];t0=time.time();dt=0
    for w in ws:
        t0=time.time();a=t.generate(w+'.',sid=sid,speed=.85);dt+=time.time()-t0;x=rapikan(np.array(a.samples),a.sample_rate);h=asr(x,a.sample_rate)
        if match(w,h): ok+=1
        else: bad.append((w,h))
    print('kokoro',sid,ok,round(dt/60,2),bad[:12],flush=True)
