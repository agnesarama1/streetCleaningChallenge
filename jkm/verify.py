"""Run from the jkm folder in streetCleaningChallenge with python3 verify.py."""
from pathlib import Path
import sys, json, csv, hashlib
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from clipp.parser import parse_instance
from clipp.scoring import calculate_score
from clipp.dp.io import problem_from_instance
from clipp.dp.objective import read_solution, evaluate, to_repo_solution
from zipfile import ZipFile
rows=[]
report=json.loads(Path('GraphRouteValidator.json').read_text())
with ZipFile('submission.zip') as archive:
    assert sorted(archive.namelist())==['j_solution.txt','k_solution.txt','m_solution.txt'] and archive.testzip() is None
    for city in ['j','k','m']:
        source=Path('inputs',city+'.txt')
        path=Path('solutions',city+'_solution.txt')
        assert archive.read(path.name)==path.read_bytes()
        inst=parse_instance(source)
        p=problem_from_instance(inst)
        r=read_solution(p,path,strict=True)
        e=evaluate(p,r)
        assert e.valid,e.errors
        s=calculate_score(inst,to_repo_solution(p,r))
        ids=[j for a in r for j in a.cleaned]
        assert len(ids)==len(set(ids))
        times=[sum(p.time[j] for j in a.streets) for a in r]
        official=report[city]
        assert official['status']=='VALID' and all(abs(official['score']-x)<1e-10 for x in [s.score,e.score])
        rows.append(dict(instance=city,score=official['score'],coverage=s.coverage,efficiency=s.efficiency,
            mandatory=official['scoreBreakdown']['cleanedMandatoryCount'],optional=official['scoreBreakdown']['cleanedOptionalCount'],
            active=sum(t>0 for t in times),travel=sum(times),max_time=max(times),limit=p.time_limit,
            sha256=hashlib.sha256(path.read_bytes()).hexdigest()))
        print(rows[-1])
print('Total j+k+m',sum(r['score'] for r in rows))
with open('scores.csv','w') as f:
    w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
