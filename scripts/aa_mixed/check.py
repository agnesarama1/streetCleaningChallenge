from clipp.dp.io import problem_from_instance
from clipp.dp.objective import evaluate,read_solution,to_repo_solution
from clipp.parser import parse_instance
from clipp.scoring import calculate_score
from pathlib import Path
import gc
def check(src,file):
    instance=parse_instance(src)
    p=problem_from_instance(instance)
    routes=read_solution(p,file,strict=True)
    e=evaluate(p,routes)
    if not e.valid: raise ValueError(e.errors[:3])
    s=calculate_score(instance,to_repo_solution(p,routes))
    clean=[j for r in routes for j in r.cleaned]
    if sorted(clean)!=[j for j in range(p.num_streets) if p.category[j]!='C'] or (e.score,s.score,s.coverage,s.efficiency,e.coverage,e.efficiency)!=(1,)*6: raise ValueError('not exact')
    times=[sum(p.time[j] for j in r.streets) for r in routes]
    useful=sum(p.time[j] for j in clean)
    return dict(score=s.score,coverage=s.coverage,efficiency=s.efficiency,waste=s.total_water_waste,streets=len(clean),travel=sum(times),useful=useful,deadheading=sum(times)-useful,deadheading_pct=100*(1-useful/sum(times)),active=sum(t>0 for t in times),fleet=len(times),maximum=max(times),limit=p.time_limit,utilization=sum(times)/(len(times)*p.time_limit))
if __name__=='__main__':
    gc.disable()
    for src in sorted(Path('AA-Gara').glob('*.txt')): print(src,check(src,src.name),flush=True)
