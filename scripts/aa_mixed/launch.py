import subprocess,time,json,resource,concurrent.futures
from pathlib import Path
start=time.monotonic()
subprocess.run(['clang++','-std=c++17','-O3','mixed.cpp','-o','portfolio'],check=True)
compile_s=time.monotonic()-start
def run(src):
    t=time.monotonic()
    with src.open() as f,open('best_'+src.name,'w') as out,open(src.stem+'.trace','w') as log:
        subprocess.run(['./portfolio','portfolio'],stdin=f,stdout=out,stderr=log,check=True)
    return src.stem,time.monotonic()-t
with concurrent.futures.ThreadPoolExecutor(3) as pool:
    times=dict(pool.map(run,sorted(Path('AA-Gara').glob('*.txt'))))
Path('times.json').write_text(json.dumps(dict(compile_s=compile_s,wall_s=time.monotonic()-start,solver_s=times,peak_child=resource.getrusage(-1).ru_maxrss)))
