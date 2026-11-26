"""Create/update a generated Runner project. Formal project metadata is never edited."""
import argparse,json,re,shutil,subprocess,sys
from pathlib import Path
from mcp import ResourceClient
ROOT=Path(__file__).resolve().parents[1]
def load_yy(path):return json.loads(re.sub(r',\s*([}\]])',r'\1',path.read_text(encoding='utf-8-sig')))
def main():
    p=argparse.ArgumentParser();p.add_argument('--destination',default='.artifacts/runner-project');p.add_argument('--extgen',default=r'D:\GM-ExtensionGenerator\extgen.exe');p.add_argument('--config',choices=['Debug','Release'],default='Release');p.add_argument('--smoke',action='store_true');a=p.parse_args()
    target=(ROOT/a.destination).resolve();target.relative_to((ROOT/'.artifacts').resolve());target.mkdir(parents=True,exist_ok=True)
    if not (target/'project.yyp').exists():shutil.copytree(ROOT/'project',target,dirs_exist_ok=True,ignore=shutil.ignore_patterns('.gmcache','out','build','*.dll','*.so'))
    config=json.loads((ROOT/'config.json').read_text());config['root']=(ROOT/'native').as_posix();config['input']=(ROOT/'api.gmidl').as_posix()
    config['gamemaker']['extension']['outputFile']=(target/'extensions/IMiniAudio/IMiniAudio.yy').as_posix()
    config_path=ROOT/'.artifacts/stage-config.json';config_path.write_text(json.dumps(config,indent=2)+'\n',newline='\n')
    subprocess.run([a.extgen,'--config',str(config_path)],cwd=ROOT,check=True)
    extension=target/'extensions/IMiniAudio';metadata=extension/'IMiniAudio.yy';doc=load_yy(metadata)
    doc.update(androidclassname='IMiniAudio',androidProps=True,androidsourcedir='AndroidSource',androidPermissions=['android.permission.RECORD_AUDIO'],description='miniaudio 0.11.26 public API bindings',extensionVersion='0.1.0')
    doc['files'][0]['ProxyFiles']=[{'$GMProxyFile':'','%Name':'IMiniAudio.dll','name':'IMiniAudio.dll','resourceType':'GMProxyFile','resourceVersion':'2.0','TargetMask':6}]
    metadata.write_text(json.dumps(doc,ensure_ascii=False,indent=2)+'\n',encoding='utf-8',newline='\n')
    for name in ('IMiniAudio_API','IMiniAudio_Internal'):shutil.copy2(ROOT/'project/scripts'/name/(name+'.gml'),target/'scripts'/name/(name+'.gml'))
    android=extension/'AndroidSource';shutil.copytree(ROOT/'.artifacts/resource-staging/IMiniAudio/AndroidSource',android,dirs_exist_ok=True)
    shutil.copytree(ROOT/'platform/android/Java',android/'Java',dirs_exist_ok=True)
    dll=ROOT/'.artifacts/bin/windows'/a.config/'IMiniAudio.dll'
    if dll.exists():shutil.copy2(dll,extension/dll.name)
    libs=ROOT/'.artifacts/bin/android'/a.config/'libs'
    if libs.exists():shutil.copytree(libs,android/'libs',dirs_exist_ok=True)
    if a.smoke:
        client=ResourceClient(target/'project.yyp')
        try:
            try:client.call('resource_info',{'EXPR':'obj_iminiaudio_test'})
            except RuntimeError:
                client.call('resource_create',{'TYPE':'object','NAME':'obj_iminiaudio_test'})
                client.call('object_event_findorcreate',{'NAME':'obj_iminiaudio_test','TYPE':'Create'})
                client.call('room_instance_create',{'ROOM':'Room','OBJECT':'obj_iminiaudio_test','X':'0','Y':'0'})
        finally:client.close()
        shutil.copy2(ROOT/'tests/gml/Create_0.gml',target/'objects/obj_iminiaudio_test/Create_0.gml')
    print('Staged project:',target/'project.yyp')
    print('Generated extension metadata:',metadata)
if __name__=='__main__':main()
