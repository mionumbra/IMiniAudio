"""Regenerate owned adapters/facade from the vendored, pinned declarations."""
import argparse,subprocess,sys
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
def main():
    p=argparse.ArgumentParser();p.add_argument('--extgen',default=r'D:\GM-ExtensionGenerator\extgen.exe');p.add_argument('--skip-extgen',action='store_true');a=p.parse_args()
    for script in ('inventory.py','generate_pcm.py','generate_samples.py','generate_channels.py','generate_preallocated.py','generate_control.py','generate.py','generate_gml.py'):
        subprocess.run([sys.executable,str(ROOT/'tools'/script)],cwd=ROOT,check=True)
    if not a.skip_extgen:subprocess.run([a.extgen,'--config',str(ROOT/'config.json')],cwd=ROOT,check=True)
if __name__=='__main__':main()
