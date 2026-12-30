from suara import *
import sherpa_onnx,random,time
P=pickle.load(open(R+'build/pron.pkl','rb'));d=R+'dl/sherpa-onnx-whisper-base.en/base.en-'
rec=sherpa_onnx.OfflineRecognizer.from_whisper(encoder=d+'encoder.int8.onnx',decoder=d+'decoder.int8.onnx',tokens=d+'tokens.txt',num_threads=1)
def asr(a,sr):
    n=int(len(a)*16000/sr);a=np.interp(np.arange(n)*sr/16000,np.arange(len(a)),a)
    s=rec.create_stream();s.accept_waveform(16000,np.concatenate([np.zeros(8000),a,np.zeros(12000)]).astype(np.float32));rec.decode_stream(s);return re.sub('[^a-z ]','',s.result.text.lower()).strip()
if __name__=='__main__':
    from srcs import zf
    random.seed(4);ws=random.sample([w for w in P['AW'] if w in P['US'] and zf(w,'en')>3.3 and len(w)>3],60)
    for m,k,us in(('en_US-ljspeech-medium','US',1),('en_US-ljspeech-high','US',1),('en_GB-cori-medium','UK',0),('en_GB-cori-high','UK',0)):
        v=V(m,2)
        for pre in('',"ðə wˈɜːd ɪz, ",'ˈaɪ sˈɛd, '):
            ok=0;bad=[];t=time.time();dt=0
            for w in ws:
                t=time.time();a=rapikan(v(pron.tts(P[k][w][0][1],us),pre=pre),v.sr);dt+=time.time()-t;h=asr(a,v.sr)
                if h.replace(' ','')==re.sub('[^a-z]','',w): ok+=1
                else: bad.append((w,h))
            print(m,repr(pre),ok,round(dt/60,3),bad[:10],flush=True)
