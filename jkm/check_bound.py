"""Independent exact certificate with fixed prices, in billionths per second."""
from fractions import Fraction as F
from pathlib import Path
import sys
sys.path.insert(0,str(Path(__file__).resolve().parent.parent))
from clipp.parser import parse_instance
from clipp.solver import VEHICLE_CAPACITIES as C
p=parse_instance(Path(__file__).parent/'inputs/m.txt')
assert p.water_waste_penalty==0.7
streets=[s for s in p.streets if s.category in ('M','O')]
L=sum(s.length for s in streets)
W=sum(s.length*(30-s.requirement) for s in streets)
prices={'S':135,'M':231,'L':127}
time=F(p.max_time*sum(prices[v] for v in p.vehicle_types),10**9)
def contribution(s):
    feasible=[F(7*s.length,10*L)-F(3*s.length*(C[v]-s.requirement),10*W)-F(prices[v]*s.time,10**9)
              for v in C if C[v]>=s.requirement]
    if s.category=='O': feasible.append(F(0))
    return max(feasible)
M=sum(contribution(s) for s in streets if s.category=='M')
O=sum(contribution(s) for s in streets if s.category=='O')
total=F(3,10)+time+M+O
print('Budget adjustment:',float(time),'Mandatory:',float(M),'Optional:',float(O))
print('Upper bound:',total,float(total))
assert total<F(89,100)
