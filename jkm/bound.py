"""Integer time prices give a verifiable upper bound after relaxing route constraints."""
from fractions import Fraction
from pathlib import Path
head,*lines,fleet=Path('inputs/m.txt').read_text().splitlines()
a=Fraction(head.split()[-1])
caps=[10,20,30]
budget=[int(head.split()[2])*fleet.split().count(c) for c in 'SML']
rows=[(int(t),int(l),c,int(w)) for x,y,d,t,l,c,w in map(str.split,lines) if c!='C']
L=sum(l for t,l,c,w in rows)
W=sum(l*(30-w) for t,l,c,w in rows)
den=a.denominator*L*W
jobs=[]
for t,l,c,w in rows:
    gains=[(i,l*(a.numerator*W-(a.denominator-a.numerator)*(v-w)*L)) for i,v in enumerate(caps) if v>=w]
    jobs.append((t,c,gains))
def upper(prices):
    total=sum(b*p for b,p in zip(budget,prices))
    for t,c,gains in jobs:
        z=max(g-prices[i]*t for i,g in gains)
        total+=z if c=='M' else max(z,0)
    return total
p=[0]*3
for shift in range(31,-1,-1):
    for rep in range(4):
        for i in range(3):
            old=p[i]
            def score(x):
                p[i]=x
                return upper(p)
            p[i]=min((old,max(0,old-2**shift),old+2**shift),key=score)
print('Prices',p,'Upper bound',float(1-a+Fraction(upper(p),den)))
