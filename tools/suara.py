"""Sintesis pelafalan tiap kata: Piper (suara domain publik) -> PCM. Kata diucapkan di dalam kalimat pengantar lalu dipotong tepat memakai durasi fonem dari model."""
import sys,os,json,re,pickle,subprocess,struct,numpy as np,onnx,onnxruntime as ort
import pron
R=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','')
HOP=256
class V:
    fr=.5
    def __init__(s,m,th=1):
        d=R+f'dl/vits-piper-{m}/';s.c=json.load(open(d+m+'.onnx.json'));o=ort.SessionOptions();o.intra_op_num_threads=th;o.inter_op_num_threads=1;o.log_severity_level=3
        g=onnx.load(d+m+'.onnx');c=[n for n in g.graph.node if n.op_type=='Ceil'];s.nc=len(c)
        g.graph.output.append(onnx.helper.make_tensor_value_info(c[0].output[0],onnx.TensorProto.FLOAT,None))
        s.s=ort.InferenceSession(g.SerializeToString(),o,providers=['CPUExecutionProvider']);s.m=s.c['phoneme_id_map'];s.sr=s.c['audio']['sample_rate']
    def raw(s,ph,ls,n=.35,nw=.4):
        ids=s.m['^']+s.m['_'];pos=[]
        for ch in ph:
            pos.append(len(ids))
            if ch in s.m: ids=ids+s.m[ch]+s.m['_']
        ids+=s.m['$'];x=np.array([ids],np.int64)
        a,w=s.s.run(None,{'input':x,'input_lengths':np.array([x.shape[1]],np.int64),'scales':np.array([n,ls,nw],np.float32)})
        return a.squeeze(),np.concatenate([[0],np.cumsum(w.squeeze())]).astype(int)*HOP,pos
    def __call__(s,ph,ls=1.15,pre='ðə wˈɜːd ɪz, ',post='.'):
        f=pre+ph+post;a,cum,pos=s.raw(f,ls)
        i=cum[pos[len(pre)-2]] if pre else 0      # sejak jeda koma
        j=cum[pos[len(pre)+len(ph)]+2] if post!='.' else len(a)
        if pre: p,q=cum[pos[len(pre)-2]],cum[pos[len(pre)]]; i=int(p+(q-p)*s.fr)
        else: i=0
        return a[i:j]
def rapikan(a,sr):
    w=sr//100;n=len(a)//w; r=np.sqrt((a[:n*w].reshape(n,w)**2).mean(1)); t=r.max()*.008; k=np.where(r>t)[0]
    i=max(0,k[0]*w-sr//30);j=min(len(a),(k[-1]+1)*w+sr//20);a=a[i:j].copy(); f=sr//200;a[:f]*=np.linspace(0,1,f);a[-f*4:]*=np.linspace(1,0,f*4)
    g=.13/np.sqrt((a**2).mean()); g=min(g,1.5/np.abs(a).max()); return np.tanh(a*g)*.97
