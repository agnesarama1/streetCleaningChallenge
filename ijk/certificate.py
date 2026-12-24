"""Verify a lower bound for the time required by the M and L fleet."""
from pathlib import Path
import sys
src=Path(sys.argv[1]) if len(sys.argv)>1 else Path(__file__).parent/'inputs/i.txt'
head,*rows,fleet=src.read_text().splitlines()
n,m,T,k,depot=map(int,head.split()[:5])
assert len(rows)==m and len(fleet.split())==k
budget=T*sum(x in ('M','L') for x in fleet.split())
D=[[10**12]*n for _ in range(n)]
for i in range(n): D[i][i]=0
degree=[0]*n
base=jobs=0
for line in rows:
    a,b,d,t,l,c,w=line.split()
    a,b,t=int(a),int(b),int(t)
    D[a][b]=D[b][a]=min(t,D[a][b])
    if c=='M' and int(w)>10:
        degree[a]+=1
        degree[b]+=1
        base+=t
        jobs+=1
for h in range(n):
    for i in range(n):
        for j in range(n):
            D[i][j]=min(D[i][j],D[i][h]+D[h][j])
odd=[i for i in range(n) if degree[i]%2]
# Twice a radius at each odd vertex. Any path pairing two such vertices
# costs at least the sum of their radii, even ignoring one-way restrictions.
r={i:min(D[i][j] for j in odd if j!=i) for i in odd}
for i in odd:
    r[i]=min(2*D[i][j]-r[j] for j in odd if i!=j)
if not all(0<=r[i]+r[j]<=2*D[i][j] for i in odd for j in odd if i!=j):
    raise ValueError('invalid certificate')
extra=(sum(r.values())+1)//2
print('Required streets:',jobs,'Odd vertices:',len(odd),'Doubled radii:',r)
print('Service:',base,'Extra >=',extra,'Total >=',base+extra,'Available:',budget,'Deficit >=',base+extra-budget)
print('INFEASIBLE' if base+extra>budget else 'No proof')
