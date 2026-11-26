"""Rebuild stable public type metadata from a local Clang JSON AST."""
import argparse
import hashlib
import json
from pathlib import Path
import subprocess
ROOT=Path(__file__).resolve().parents[1]

def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--clang')
    parser.add_argument('--ast',type=Path)
    args=parser.parse_args()
    artifact=ROOT/'.artifacts/miniaudio-ast.json'
    artifact.parent.mkdir(parents=True,exist_ok=True)
    if args.clang:
        clang=Path(args.clang)
        sysroot=clang.parent.parent/'sysroot'
        with artifact.open('w',encoding='utf-8') as output:
            subprocess.run([str(clang),'--target=aarch64-linux-android26',f'--sysroot={sysroot}','-x','c','-fsyntax-only','-Xclang','-ast-dump=json',str(ROOT/'third_party/miniaudio/miniaudio.h')],check=True,stdout=output)
    tree=json.loads((args.ast or artifact).read_text(encoding='utf-8-sig'))
    allnodes={}
    def collect(node):
        if 'id' in node and (node.get('completeDefinition') or node['id'] not in allnodes): allnodes[node['id']]=node
        for child in node.get('inner',[]): collect(child)
    collect(tree)
    named_records={n.get("name"):n for n in allnodes.values() if n.get("kind")=="RecordDecl" and n.get("completeDefinition") and n.get("name")}
    def record(fields):
        result=[]
        children={node['id']:node for node in fields if node.get('kind')=='RecordDecl' and node.get('completeDefinition')}
        for node in fields:
            if node.get('kind')!='FieldDecl' or not node.get('name'): continue
            item={'name':node['name'],'type':node['type']['qualType'],'canonical':node['type'].get('desugaredQualType',node['type']['qualType'])}
            nested=next((child for child in children.values() if child.get('loc',{}).get('line') and f":{child['loc']['line']}:" in item['type']),None)
            if nested: item['fields']=record(nested.get('inner',[]))
            if node.get('isBitfield'): item['bitfield']=True
            result.append(item)
        return result
    types={}; records={}; enums={}; functions={}
    public={entry['upstream'] for entry in json.loads((ROOT/'bindings/upstream.json').read_text())['functions']}
    for node in tree.get('inner',[]):
        name=node.get('name','')
        if node.get('kind')=='FunctionDecl' and name in public:
            functions[name]={'return':node['type']['qualType'].split('(',1)[0].strip(), 'parameters':[{'name':param.get('name',f'arg{index}'),'type':param['type']['qualType'],'canonical':param['type'].get('desugaredQualType',param['type']['qualType'])} for index,param in enumerate(child for child in node.get('inner',[]) if child['kind']=='ParmVarDecl')], 'variadic':node.get('variadic',False)}
        if node.get('kind')!='TypedefDecl' or not name.startswith('ma_'): continue
        types[name]=node['type'].get('desugaredQualType',node['type']['qualType'])
        pending=list(node.get('inner',[])); declaration=None
        while pending:
            item=pending.pop(0)
            tag=item.get('ownedTagDecl') or item.get('decl')
            if tag and tag.get('kind') in ('RecordDecl','EnumDecl'):
                declaration=allnodes.get(tag['id']); break
            pending.extend(item.get('inner',[]))
        if declaration and declaration.get('kind')=='RecordDecl' and not declaration.get('completeDefinition'):
            declaration=named_records.get(declaration.get('name'),declaration)
        if not declaration or any(mark in types[name] for mark in ('*','(','[')): continue
        if declaration['kind']=='RecordDecl' and declaration.get('completeDefinition'):
            records[name]={'kind':declaration.get('tagUsed','struct'),'fields':record(declaration.get('inner',[]))}
        if declaration['kind']=='EnumDecl':
            entries=[]; value=-1
            for member in declaration.get('inner',[]):
                if member['kind']!='EnumConstantDecl': continue
                explicit=next((item.get('value') for item in member.get('inner',[]) if 'value' in item),None)
                value=int(explicit) if explicit is not None else value+1
                entries.append({'name':member['name'],'value':value})
            enums[name]=entries
    constants={}
    for node in allnodes.values():
        if node.get('kind')=='EnumDecl':
            value=-1
            for member in node.get('inner',[]):
                if member.get('kind')!='EnumConstantDecl':continue
                pending=[member];explicit=None
                while pending:
                    child=pending.pop(0)
                    if child.get('kind')=='ConstantExpr' and 'value' in child:explicit=child['value'];break
                    pending.extend(child.get('inner',[]))
                value=int(explicit) if explicit is not None else value+1
                if member.get('name','').startswith('MA_'):constants[member['name']]=value
    result={'constants':constants,'schemaVersion':1,'headerSha256':hashlib.sha256((ROOT/'third_party/miniaudio/miniaudio.h').read_bytes()).hexdigest(),'functions':functions,'types':types,'records':records,'enums':enums}
    output=ROOT/'bindings/types.json'
    output.write_text(json.dumps(result,indent=2,sort_keys=True)+'\n',encoding='utf-8',newline='\n')
    print(f'Type metadata: {len(functions)} public functions, {len(records)} records, {len(enums)} enums')
if __name__=='__main__': main()
