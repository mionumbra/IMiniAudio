"""Bundle a staged extension and its public docs for review/distribution."""
import argparse,hashlib,json,shutil,zipfile
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
def main():
    p=argparse.ArgumentParser();p.add_argument('--stage',default='.artifacts/runner-project');p.add_argument('--output',default='.artifacts/dist/IMiniAudio-0.1.0.zip');a=p.parse_args()
    stage=(ROOT/a.stage).resolve();stage.relative_to((ROOT/'.artifacts').resolve())
    files={}
    for folder in ('extensions/IMiniAudio','scripts/IMiniAudio_API','scripts/IMiniAudio_Internal'):
        for source in (stage/folder).rglob('*'):
            if source.is_file() and source.suffix not in ('.pdb','.ilk'):files[source.relative_to(stage).as_posix()]=source
    for name in ('README.md','HANDOVER.md','AGENTS.md','project/AGENTS.md','third_party/miniaudio/LICENSE'):
        files[name]=ROOT/name
    # Preserve handover navigation and its linked topics in the review bundle.
    for folder in ('docs','examples'):
        for source in (ROOT/folder).rglob('*'):
            if source.is_file():files[source.relative_to(ROOT).as_posix()]=source
    if not any(x.endswith('IMiniAudio.dll') for x in files):raise SystemExit('Build and stage the Windows DLL first')
    manifest={name:hashlib.sha256(path.read_bytes()).hexdigest() for name,path in sorted(files.items())}
    output=(ROOT/a.output).resolve();output.relative_to((ROOT/'.artifacts').resolve());output.parent.mkdir(parents=True,exist_ok=True)
    with zipfile.ZipFile(output,'w',zipfile.ZIP_DEFLATED) as archive:
        for name,path in sorted(files.items()):archive.write(path,name)
        archive.writestr('sha256.json',json.dumps(manifest,indent=2)+'\n')
    checksum=hashlib.sha256(output.read_bytes()).hexdigest()
    output.with_suffix(output.suffix+'.sha256').write_text(checksum+'  '+output.name+'\n',encoding='utf-8',newline='\n')
    print('Review bundle:',output,'files',len(files))
    print('SHA256:',checksum)
    print('This zip is a file bundle, not a .yymps package or evidence of Android device validation.')
if __name__=='__main__':main()
