"""Exact upper bounds for these all-L instances. Run after route validation."""
from fractions import Fraction
from pathlib import Path
import json
root=Path(__file__).resolve().parent
report=json.loads((root/'GraphRouteValidator.json').read_text())
total=Fraction()
for name in sorted(report):
    with (root/'inputs'/name/'instance.txt').open() as f:
        n,m,t,k,d,a=f.readline().split()
        alpha=Fraction(a)
        arcs=[f.readline().split() for _ in range(int(m))]
        assert f.read().split()==['L']*int(k)
    rows=(root/'solutions'/(name+'_solution.txt')).read_text().splitlines()
    ids=[int(x) for line in rows[3::3] for x in line.split()]
    clean=set(ids)
    assert len(ids)==len(clean) and report[name]['status']=='VALID'
    eligible={i:(int(r[4]),int(r[6]),r[5]) for i,r in enumerate(arcs) if r[5]!='C'}
    L=sum(l for l,r,c in eligible.values())
    W=sum(l*(30-r) for l,r,c in eligible.values())
    # All gains use the same positive denominator q*L*W.
    p,q=alpha.numerator,alpha.denominator
    gain={i:l*(p*W-(q-p)*(30-r)*L) for i,(l,r,c) in eligible.items()}
    best={i for i,(_,_,c) in eligible.items() if c=='M' or gain[i]>0}
    assert best==clean
    bound=1-alpha+Fraction(sum(gain[i] for i in best),q*L*W)
    actual=alpha*Fraction(sum(eligible[i][0] for i in clean),L)+(1-alpha)*(1-Fraction(sum(eligible[i][0]*(30-eligible[i][1]) for i in clean),W))
    assert bound==actual and abs(float(actual)-report[name]['score'])<1e-10
    total+=actual
    print(name, 'score',float(actual),'bound',bound,'gap',bound-actual)
print('Total',float(total))
