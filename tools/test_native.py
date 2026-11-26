"""Configure, build and test sequentially; a failed build never runs stale binaries."""
import argparse,subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
def main():
 p=argparse.ArgumentParser();p.add_argument('--config',default='Debug',choices=['Debug','Release']);a=p.parse_args()
 build=ROOT/'.artifacts/build-foundation';log=ROOT/'.artifacts/build-runtime.log';log.parent.mkdir(exist_ok=True)
 subprocess.run(['cmake','-S',str(ROOT/'tests/native'),'-B',str(build),'-G','Visual Studio 18 2026','-A','x64'],check=True)
 with log.open('w',encoding='utf-8') as output:
  result=subprocess.run(['cmake','--build',str(build),'--config',a.config],stdout=output,stderr=subprocess.STDOUT)
 if result.returncode:
  print(log.read_text(encoding='utf-8',errors='replace')[-10000:]);raise SystemExit(result.returncode)
 subprocess.run(['ctest','--test-dir',str(build),'-C',a.config,'--output-on-failure'],check=True)
if __name__=='__main__':main()
