"""Rakit kamus.dat: isi + atlas huruf + ikon; tulis src/gen.h"""
import pickle,struct,os,sys,numpy as np,freetype,ikon
R=os.path.join(os.path.dirname(os.path.abspath(__file__)),'..','..','');I='/usr/share/fonts/opentype/inter/Inter-'
S,nE,nI=pickle.load(open(R+'build/isi.pkl','rb'))
used=set()
for t,b in S:
    if t[1:] in('STR','BRF','REC'): used|=set(b.decode('utf8'))
src=''.join(open(f'../src/{f}',encoding='utf8').read() for f in('app.c','bunyi.h') if os.path.exists(f'../src/{f}'))
used|=set(src);used={c for c in used if ord(c)>=32}|set(map(chr,range(32,127)))
CAD={'ɪ'}   # tidak ada di Inter: ambil dari Source Sans 3
F=freetype.Face(I+'Regular.otf');mis=[c for c in used if not F.get_char_index(c) and c not in CAD];print('tanpa glif:',mis);used-=set(mis)
IPA='ɪʊəɜɔɒʌæɑθðʃʒŋɡˈˌːaeiouːbdfhjklmnprstvwzɹ/, ‘’·'
FB=__import__('subprocess').run(['fc-match','-f','%{file}','DejaVu Sans:charset=026a'],capture_output=True,text=True).stdout;print('cadangan',FB)
FT=[('R13','Regular',13,used),('B13','SemiBold',13,used),('R11','Regular',11,used),('B24','SemiBold',23,{c for c in used if ord(c)<127}),('R16','Medium',16,{c for c in used if ord(c)<127 or c in IPA or c in 'éèêÉÈÊ–'})]
def swz(a):   # A8 -> T4 swizzled
    q=((a.astype(int)*15+127)//255).astype(np.uint8);h,w=q.shape;b=q[:,0::2]|(q[:,1::2]<<4);bw=w//2
    return b.reshape(h//8,8,bw//16,16).swapaxes(1,2).tobytes()
glyph=b'';meta=b'';tex=b'';ntex=0;texi=[];gi=0
W,H=512,256
A=np.zeros((H,W),np.uint8);x=y=rh=0;pages=[]
for nm,st,px,cs in FT:
    f=freetype.Face(I+st+'.otf');f.set_char_size(int(px*64));cs=sorted(cs,key=ord);g0=gi;f0=f;fb=freetype.Face(FB);fb.set_char_size(int(px*1.1*64))
    for c in cs:
        f=fb if c in CAD else f0
        f.load_char(c,freetype.FT_LOAD_TARGET_LIGHT|freetype.FT_LOAD_RENDER);b=f.glyph.bitmap;w,h=b.width,b.rows
        a=np.array(b.buffer,np.uint8).reshape(h,b.pitch)[:,:w] if w and h else np.zeros((0,0),np.uint8)
        if w%2: a=np.pad(a,((0,0),(0,1)));
        w2=a.shape[1] if h else 0
        if x+w2+1>W:x=0;y+=rh+1;rh=0
        if y+h+1>H: pages.append(A);A=np.zeros((H,W),np.uint8);x=y=rh=0
        if h: A[y:y+h,x:x+w2]=a
        adv=round(f.glyph.linearHoriAdvance/65536*4)   # seperempat piksel
        glyph+=struct.pack('<HHHBBbbBB',ord(c),x,y,w2 if h else 0,h,f.glyph.bitmap_left,f.glyph.bitmap_top,adv,len(pages));gi+=1
        x+=w2+1;rh=max(rh,h)
    f=f0
    meta+=struct.pack('<HHHH',g0,gi-g0,px,round(f.size.ascender/64))
pages.append(A)
used_h=y+rh+1;h2=64
while h2<used_h:h2*=2
pages[-1]=pages[-1][:h2]
ic,hd=ikon.build()
S=S+[('GLYF',glyph),('FONT',meta),('IKON',swz(ic))]+[(f'TEX{i}',swz(p)) for i,p in enumerate(pages)]
hdr=b'LEMA'+struct.pack('<III',len(S),nE,nI);off=16+16*len(S);off=(off+63)&~63;d=b'';tab=b''
for t,b in S:
    tab+=t.encode().ljust(8,b'\0')+struct.pack('<II',off+len(d),len(b));d+=b;d+=b'\0'*(-len(d)%64)
o=(hdr+tab).ljust(off,b'\0')+d
open(R+'app/kamus.dat','wb').write(o)
E_=['/* dibuat otomatis oleh tools/paket.py */','enum { '+', '.join('F_'+x[0] for x in FT)+', F_N };',f'#define TEX_N {len(pages)}',f'#define TEX_LAST_H {h2}']+hd
open('../src/gen.h','w').write('\n'.join(E_)+'\n')
print('kamus.dat',len(o)//1024,'K; halaman huruf',len(pages),h2,'glif',gi)
