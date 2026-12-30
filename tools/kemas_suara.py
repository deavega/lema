"""suara_us.dat / suara_uk.dat: 'LSU1', jumlah, ofset, potongan MP3 urut id lema"""
import pickle,struct,os,sys
R=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','')
P=pickle.load(open(R+'build/pron.pkl','rb'));ids=P['AW']+[f'{w}#{i}' for w,i in P['EXTRA']]
for k in('us','uk'):
    O=pickle.load(open(R+f'build/suara_{k}.pkl','rb'));off=[8+4*(len(ids)+1)];b=[]
    al={w:r[1:] for w,r in P['REC'].items() if r[0]=='@'};kosong=0
    for w in ids:
        x=O.get(w) or O.get(al.get(w,''));x=x[1] if x else b'';kosong+=not x;b.append(x);off.append(off[-1]+len(x))
    open(R+f'app/suara_{k}.dat','wb').write(b'LSU1'+struct.pack('<I',len(ids))+struct.pack(f'<{len(off)}I',*off)+b''.join(b));print(k,len(ids),'kosong',kosong,off[-1]//1024,'K, terbesar',max(map(len,b)))
