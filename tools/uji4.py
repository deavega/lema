import sys
from uji3 import *
import uji3
a=sys.argv[1]
T=[('en_US-libritts_r-medium','US',1,250),('en_US-libritts_r-medium','US',1,800)] if a=='u' else [('en_GB-cori-medium','UK',0,0),('en_GB-vctk-medium','UK',0,60)]
for m,k,us,sid in T:
    for pre in('ðə wˈɜːd ɪz, ','plˈiːz sˈeɪ, '):
        for fr in(.5,.8,1.0):
            for ls in (1.2,):
                V.fr=fr; r=run(m,k,us,ls,sid,60,pre); print(m,sid,pre,fr,ls,r[0],[f'{x}>{y[:14]}' for x,y in r[1]],flush=True)
