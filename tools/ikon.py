"""Ikon garis + cakram sudut -> A8"""
import cairocffi as C, numpy as np, math
RAD=(3,4,6,8,11)
def surf(w,h,fn,lw=1.6):
    s=C.ImageSurface(C.FORMAT_A8,w,h);c=C.Context(s);c.set_line_width(lw);c.set_line_cap(C.LINE_CAP_ROUND);c.set_line_join(C.LINE_JOIN_ROUND);fn(c);s.flush()
    return np.frombuffer(s.get_data(),np.uint8).reshape(h,s.get_stride())[:,:w].copy()
def poly(c,p,close=False,fill=False):
    c.move_to(*p[0]);[c.line_to(*q) for q in p[1:]]
    if close:c.close_path()
    c.fill() if fill else c.stroke()
def cari(c):c.arc(7,7,4.6,0,7);c.stroke();poly(c,[(10.4,10.4),(14,14)])
def suara(c):
    poly(c,[(2,6),(4.8,6),(8.4,2.8),(8.4,13.2),(4.8,10),(2,10)],True,True);c.arc(8.6,8,3.2,-.8,.8);c.stroke();c.arc(8.6,8,6,-.8,.8);c.stroke()
def tanda(c,f=0):
    c.move_to(4,2.4);c.line_to(12,2.4);c.line_to(12,13.6);c.line_to(8,10.6);c.line_to(4,13.6);c.close_path()
    if f:c.fill_preserve()
    c.stroke()
def jam(c):c.arc(8,8,5.8,0,7);c.stroke();poly(c,[(8,4.8),(8,8),(10.4,9.6)])
def buku(c):
    c.move_to(8,4.4);c.curve_to(6.4,3,4,2.8,2,3.2);c.line_to(2,12.4);c.curve_to(4,12,6.4,12.2,8,13.6);c.curve_to(9.6,12.2,12,12,14,12.4);c.line_to(14,3.2);c.curve_to(12,2.8,9.6,3,8,4.4);c.line_to(8,13.4);c.stroke()
def tukar(c):poly(c,[(3,5.5),(13,5.5)]);poly(c,[(10.4,3),(13,5.5),(10.4,8)]);poly(c,[(13,10.8),(3,10.8)]);poly(c,[(5.6,8.4),(3,10.8),(5.6,13.4)])
def tema(c):c.arc(8,8,5.6,0,7);c.stroke();c.arc(8,8,5.6,-math.pi/2,math.pi/2);c.fill()
def info(c):c.arc(8,8,5.8,0,7);c.stroke();poly(c,[(8,7.4),(8,11)]);c.arc(8,5,.9,0,7);c.fill()
def dadu(c):
    c.rectangle(2.8,2.8,10.4,10.4);c.stroke()
    for x,y in((5.6,5.6),(8,8),(10.4,10.4)):c.arc(x,y,1,0,7);c.fill()
def hapus(c):poly(c,[(1.6,8),(5.4,3.6),(14,3.6),(14,12.4),(5.4,12.4)],True);poly(c,[(8,6.2),(11.4,9.8)]);poly(c,[(11.4,6.2),(8,9.8)])
def spasi(c):poly(c,[(2.4,7),(2.4,10.6),(13.6,10.6),(13.6,7)])
def ring(f):
    def g(c):c.set_line_width(1.1);c.arc(7,7,6.2,0,7);c.stroke();c.set_line_width(1.4);f(c)
    return g
B={'BX':lambda c:(poly(c,[(4.6,4.6),(9.4,9.4)]),poly(c,[(9.4,4.6),(4.6,9.4)])),'BO':lambda c:(c.arc(7,7,3.1,0,7),c.stroke()),'BS':lambda c:poly(c,[(4.5,4.5),(9.5,4.5),(9.5,9.5),(4.5,9.5)],True),'BT':lambda c:poly(c,[(7,3.8),(10.2,9.2),(3.8,9.2)],True)}
IC=[('CARI',16,16,cari),('SUARA',16,16,suara),('TANDA',16,16,tanda),('TANDAF',16,16,lambda c:tanda(c,1)),('JAM',16,16,jam),('BUKU',16,16,buku),('TUKAR',16,16,tukar),('TEMA',16,16,tema),('INFO',16,16,info),('DADU',16,16,dadu),('HAPUS',16,16,hapus),('SPASI',16,16,spasi)]
IC+=[(k,14,14,ring(f)) for k,f in B.items()]
IC+=[('KANAN',8,12,lambda c:poly(c,[(2.4,2.4),(6,6),(2.4,9.6)]))]
IC+=[(f'D{r}',2*r,2*r,(lambda r:lambda c:(c.arc(r,r,r,0,7),c.fill()))(r)) for r in RAD]
def build(W=128,H=64):
    A=np.zeros((H,W),np.uint8);x=y=rh=0;h=['enum { '+', '.join('IC_'+i[0] for i in IC)+', IC_N };','static const unsigned char IC_R[IC_N][4] = {']
    for n,w,hh,f in IC:
        if x+w+1>W:x=0;y+=rh+1;rh=0
        A[y:y+hh,x:x+w]=surf(w,hh,f);h.append(f'  {{{x},{y},{w},{hh}}},');x+=w+1;rh=max(rh,hh)
    assert y+rh<=H,(y,rh);h.append('};');return A,h
