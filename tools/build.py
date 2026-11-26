"""Build the generated extension; compiler and SDK paths can be overridden."""
import argparse,os,shutil,subprocess
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
def main():
    p=argparse.ArgumentParser();p.add_argument('--target',choices=['windows','android'],default='windows');p.add_argument('--config',choices=['Debug','Release'],default='Release')
    p.add_argument('--generator',default='Visual Studio 18 2026');p.add_argument('--ndk',default=os.environ.get('ANDROID_NDK_HOME',r'D:\Android\Sdk\ndk\30.0.15729638'));p.add_argument('--ninja',default=shutil.which('ninja') or r'D:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\Ninja\ninja.exe');a=p.parse_args()
    out=ROOT/'.artifacts/bin'/a.target/a.config;out.mkdir(parents=True,exist_ok=True)
    build=ROOT/('.artifacts/build-extension' if a.target=='windows' else '.artifacts/build-android-arm64')
    command=['cmake','-S',str(ROOT/'native'),'-B',str(build)]
    if a.target=='windows':command+=['-G',a.generator,'-A','x64','-DEXT_OUTPUT_DIR='+out.as_posix()]
    else:command+=['-G','Ninja','-DCMAKE_MAKE_PROGRAM='+Path(a.ninja).as_posix(),'-DCMAKE_TOOLCHAIN_FILE='+Path(a.ndk).as_posix()+'/build/cmake/android.toolchain.cmake','-DANDROID_ABI=arm64-v8a','-DANDROID_PLATFORM=android-26','-DANDROID_STL=c++_static','-DCMAKE_BUILD_TYPE='+a.config,'-DEXT_ANDROID_OUTPUT_DIR='+out.as_posix()]
    subprocess.run(command,cwd=ROOT,check=True)
    subprocess.run(['cmake','--build',str(build),'--config',a.config,'-j','4'],cwd=ROOT,check=True)
    print('Binary output:',out)
if __name__=='__main__':main()
