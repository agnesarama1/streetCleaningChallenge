"""Run from repo with python3 scripts/aa_mixed/run.py INPUT NEW_DIRECTORY."""
from pathlib import Path
import sys, os, subprocess, shutil
here=Path(__file__).resolve().parent
src=Path(sys.argv[1]).resolve()
root=Path(sys.argv[2]).resolve()
inputs=sorted(src.glob('*.txt'))
if not inputs: raise ValueError('No instances')
root.mkdir(parents=True,exist_ok=False)
wd=root/'work'
wd.mkdir()
(wd/'AA-Gara').symlink_to(src,target_is_directory=True)
shutil.copy(here/'mixed.cpp',wd)
env=dict(os.environ,PYTHONPATH=str(here.parents[1]))
def run(name):
    subprocess.run([sys.executable,here/name],cwd=wd,env=env,check=True)
run('launch.py')
for f in inputs:
    with f.open() as inp,(wd/f.name).open('x') as out:
        subprocess.run([wd/'portfolio'],stdin=inp,stdout=out,check=True)
run('report.py')
