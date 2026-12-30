"""ICON0 dan PIC1: jejaring fitur, garis halus, palet dua warna"""
import cairocffi as C, math, random
from PIL import Image
rgb=lambda h:tuple((h>>s&255)/255 for s in(16,8,0))
K=4
def kanvas(w,h):
    s=C.ImageSurface(C.FORMAT_RGB24,w*K,h*K);c=C.Context(s);c.scale(K,K);c.set_line_cap(1);return s,c
def keluar(s,n,w,h):s.write_to_png('/tmp/x.png');Image.open('/tmp/x.png').convert('RGB').resize((w,h),Image.LANCZOS).save('../media/'+n)
def bg(c,w,h,st):
    g=C.LinearGradient(0,0,w,h)
    for o,k in st:g.add_color_stop_rgb(o,*rgb(k))
    c.set_source(g);c.paint()
def cahaya(c,x,y,r,k,a):
    g=C.RadialGradient(x,y,0,x,y,r);g.add_color_stop_rgba(0,*rgb(k),a);g.add_color_stop_rgba(1,*rgb(k),0);c.set_source(g);c.new_path();c.arc(x,y,r,0,7);c.fill()
def huruf(c,fam,px):c.select_font_face(fam,0,0);c.set_font_size(px)
def teks(c,s,x,y,px,k,a=1,fam='Inter Medium',al=0,sp=0):
    huruf(c,fam,px);w=sum(c.text_extents(ch)[4]+sp for ch in s)-sp;x-=w*al;c.set_source_rgba(*rgb(k),a)
    for ch in s:c.move_to(x,y);c.show_text(ch);x+=c.text_extents(ch)[4]+sp
    return w
def garis(c,a,b,w,k,a0,a1):
    g=C.LinearGradient(*a,*b);g.add_color_stop_rgba(0,*rgb(k),a0);g.add_color_stop_rgba(1,*rgb(k),a1);c.set_source(g);c.set_line_width(w);c.new_path();c.move_to(*a);c.line_to(*b);c.stroke()
def titik(c,x,y,r,k,a=1):c.new_path();c.arc(x,y,r,0,7);c.set_source_rgba(*rgb(k),a);c.fill()
INK,TEAL,INDIGO=0x1C2B4D,0x17A08C,0x5B74E8
# ---------- ikon: lambang jejaring kecil + nama ----------
s,c=kanvas(144,80);bg(c,144,80,((0,0xDFF8EF),(1,0xDCE6FF)))
A,B_,D=(20,50),(33,28),(46,50)
for p,q in((A,B_),(B_,D),(D,A)):garis(c,p,q,2.4,INK,1,1)
for p,k in((A,TEAL),(B_,INK),(D,INDIGO)):titik(c,*p,6,k)
teks(c,'Lema',60,49.5,27,INK,1,'Inter SemiBold',0,-.5)
keluar(s,'ICON0.PNG',144,80)
# ---------- latar XMB: bola jejaring ----------
s,c=kanvas(480,272);bg(c,480,272,((0,0x74CDBB),(.55,0x7DB7DC),(1,0x8E9FEC)))
X,Y,R=352,330,186;cahaya(c,X,Y-60,250,0xFFFFFF,.28)
V=[];n=230;ga=math.pi*(3-5**.5)
for i in range(n):
    z=1-2*(i+.5)/n;r=(1-z*z)**.5;t=ga*i;V.append((r*math.cos(t),z,r*math.sin(t)))
ct,st=math.cos(.5),math.sin(.5)
V=[(x,y*ct-z*st,y*st+z*ct) for x,y,z in V]
S=[(X+x*R,Y+y*R,z) for x,y,z in V]
for i in range(n):
    q=sorted(range(n),key=lambda j:sum((a-b)**2 for a,b in zip(V[i],V[j])))[1:6]
    for j in q:
        if j<i and i in sorted(range(n),key=lambda k:sum((a-b)**2 for a,b in zip(V[k],V[j])))[1:6]: continue
        d=(S[i][2]+S[j][2])/2;a=.10+.42*max(0,d) if d>-.15 else .05
        garis(c,S[i][:2],S[j][:2],.7,0xFFFFFF,a,a)
for x,y,z in S:titik(c,x,y,.9+1.1*max(0,z),0xFFFFFF,.25+.6*max(0,z) if z>-.15 else .12)
# simpul fitur: titik jejaring terdekat dengan posisi yang diinginkan
W=[('dictionary',262,196),('thesaurus',322,162),('collocation',324,222),('pronunciation',246,250),('lemma',431,192),('synonym',389,234)]
pk=set()
for t,x,y in W:
    i=min((i for i in range(n) if S[i][2]>.05 and i not in pk),key=lambda i:(S[i][0]-x)**2+(S[i][1]-y)**2);pk.add(i);x,y,_=S[i]
    cahaya(c,x,y,13,0xFFFFFF,.75);titik(c,x,y,3.1,0xFFFFFF);titik(c,x,y,1.4,INDIGO)
    huruf(c,'Inter SemiBold',12);w=c.text_extents(t)[4];al=1 if x+9+w>472 else 0
    teks(c,t,x+(-9 if al else 9),y+4,12,0x14264A,1,'Inter SemiBold',al)
keluar(s,'PIC1.PNG',480,272)
