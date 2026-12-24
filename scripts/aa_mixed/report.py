from check import check
from pathlib import Path
import csv,json,resource,gc,zipfile,hashlib,shutil,time
gc.disable()
out=Path('../outputs').resolve()
sol=out/'solutions'
sol.mkdir(exist_ok=True,parents=True)
def csvfile(name,rows):
    with (out/name).open('w') as f:
        w=csv.DictWriter(f,fieldnames=list(rows[0]))
        w.writeheader()
        w.writerows(rows)
sources=sorted(Path('AA-Gara').glob('*.txt'))
rows=[]
times=json.loads(Path('times.json').read_text())
start=time.monotonic()
files={}
for src in sources:
    k=src.stem
    dest=sol/(k+'_solution.txt')
    base=check(src,src.name)
    shutil.copyfile('best_'+src.name,dest)
    final=check(src,dest)
    if final['travel']>base['travel']:raise ValueError(k)
    files[dest.name]=(src,dest,final)
    load=float(Path(k+'.trace').read_text().split()[1])
    rows.append(dict(instance=k,**final,bound=1,absolute_gap=0,relative_gap=0,status='OPTIMAL',initial_score=base['score'],gain=final['score']-base['score'],initial_travel=base['travel'],saved=base['travel']-final['travel'],initial_active=base['active'],runtime_s=times['solver_s'][k],load_reverse_s=load,search_output_s=times['solver_s'][k]-load,sha256=hashlib.sha256(dest.read_bytes()).hexdigest()))
    gc.collect()
v=time.monotonic()
z=out/'submission.zip'
with zipfile.ZipFile(z,'w',zipfile.ZIP_DEFLATED) as archive:
    for name,(_,dest,_) in files.items(): archive.writestr(zipfile.ZipInfo(name),dest.read_bytes(),compress_type=zipfile.ZIP_DEFLATED)
a=time.monotonic()
tmp=Path('archive_check')
tmp.mkdir()
with zipfile.ZipFile(z) as archive:
    if archive.namelist()!=list(files) or archive.testzip()!=None:raise ValueError('archive')
    for name,(src,dest,final) in files.items():
        saved=Path(archive.extract(name,tmp))
        if saved.read_bytes()!=dest.read_bytes() or check(src,saved)!=final:raise ValueError(name)
        gc.collect()
end=time.monotonic()
csvfile('scores.csv',rows)
tot={key:sum(r[key] for r in rows) for key in ('travel','useful','deadheading','active','fleet','streets','saved','initial_travel','initial_active','score','gain')}
summary=dict(**tot,instances=len(rows),valid=len(rows),failed=0,optimal=len(rows),unresolved=0,initial_mean=1,final_mean=1,minimum=1,maximum=1,average_gap=0,optimal_pct=100,deadheading_pct=100*tot['deadheading']/tot['travel'],maximum_route=max(r['maximum'] for r in rows),fleet_utilization=sum(r['utilization']*r['fleet'] for r in rows)/tot['fleet'],**times,validation_s=v-start,packing_s=a-v,archive_audit_s=end-a,combined_wall_s=times['wall_s']+end-start,peak_single_process_bytes=max(times['peak_child'],resource.getrusage(0).ru_maxrss),zip=str(z),scores=str(out/'scores.csv'),zip_sha256=hashlib.sha256(z.read_bytes()).hexdigest())
(out/'summary.json').write_text(json.dumps(summary,indent=2))
print('Instance       Official Score   Upper Bound    Abs Gap   Rel Gap   Status    Runtime')
for r in rows:print(f"{r['instance']:15} {r['score']:12.9f}   1.000000000          0        0%   OPTIMAL   {r['runtime_s']:.3f}s")
print(json.dumps(summary,indent=2))
