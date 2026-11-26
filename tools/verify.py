"""Check pinned inputs, declaration inventory, Python tests and generator stability."""
import argparse,hashlib,json,subprocess,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
def digest(path):return hashlib.sha256(path.read_bytes()).hexdigest()
def snapshot():
    paths=list((ROOT/'bindings').glob('*.json'))+list((ROOT/'native/src/iminiaudio').glob('*.generated.*'))+[ROOT/'project/scripts/IMiniAudio_API/IMiniAudio_API.gml',ROOT/'docs/generated/public-api.md']
    return {p.relative_to(ROOT).as_posix():digest(p) for p in paths}
def main():
    parser=argparse.ArgumentParser();parser.add_argument('--check-generated',action='store_true');args=parser.parse_args()
    for item in json.loads((ROOT/'third_party/lock.json').read_text())['sources']:
        if digest(ROOT/item['path'])!=item['sha256']:raise SystemExit('Pinned dependency hash mismatch: '+item['path'])
    print('Pinned dependency digests: PASS',flush=True)
    subprocess.run([sys.executable,str(ROOT/'tools/inventory.py'),'--check'],cwd=ROOT,check=True)
    subprocess.run([sys.executable,'-m','unittest','discover','-s','tests','-p','test_*.py','-v'],cwd=ROOT,check=True)
    if args.check_generated:
        before=snapshot();subprocess.run([sys.executable,str(ROOT/'tools/generate_all.py'),'--skip-extgen'],cwd=ROOT,check=True)
        after=snapshot();changed=[p for p in before.keys()|after.keys() if before.get(p)!=after.get(p)]
        if changed:raise SystemExit('Generated files were stale: '+', '.join(changed))
        print('Adapter generation stability: PASS')
if __name__=='__main__':main()
