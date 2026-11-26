"""Copy generated Android sources and built libraries into the formal project.
Does not modify .yy/.yyp metadata. Run generate_all.py before syncing new glue.
"""
import argparse,hashlib,shutil
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--config',choices=['Debug','Release'],default='Release')
    parser.add_argument('--platform',choices=['all','windows','android'],default='all')
    args=parser.parse_args()
    extension=ROOT/'project/extensions/IMiniAudio'
    transfers=[]
    if args.platform in ('all','windows'):
        transfers.append((ROOT/'.artifacts/bin/windows'/args.config/'IMiniAudio.dll',extension/'IMiniAudio.dll'))
    if args.platform in ('all','android'):
        generated=ROOT/'.artifacts/resource-staging/IMiniAudio/AndroidSource/Java/code_gen'
        library=ROOT/'.artifacts/bin/android'/args.config/'libs/arm64-v8a/libIMiniAudio.so'
        # Existing committed glue makes a build from a fresh checkout sufficient.
        if generated.is_dir():
            for source in generated.rglob('*'):
                if source.is_file():transfers.append((source,extension/'AndroidSource/Java/code_gen'/source.relative_to(generated)))
        elif not (extension/'AndroidSource/Java/code_gen/IMiniAudioInternal.java').is_file():
            raise SystemExit('Generate Android glue first: python tools/generate_all.py')
        for source in (ROOT/'platform/android/Java').rglob('*.java'):
            transfers.append((source,extension/'AndroidSource/Java'/source.relative_to(ROOT/'platform/android/Java')))
        transfers.append((library,extension/'AndroidSource/libs/arm64-v8a/libIMiniAudio.so'))
    for source,destination in transfers:
        if not source.is_file():raise SystemExit('Missing build output: '+str(source))
        destination.resolve().relative_to(extension.resolve())
    for source,destination in transfers:
        destination.parent.mkdir(parents=True,exist_ok=True)
        shutil.copy2(source,destination)
        if hashlib.sha256(source.read_bytes()).digest()!=hashlib.sha256(destination.read_bytes()).digest():
            raise SystemExit('Copy verification failed: '+str(destination))
        print('Synced:',destination.relative_to(ROOT).as_posix())
    print('Formal project libraries/sources updated; resource metadata unchanged.')
if __name__=='__main__':main()
