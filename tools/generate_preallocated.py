"""Adapt caller-owned heap APIs using checked, aligned managed storage."""
import json
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1];m=json.loads((ROOT/'bindings/types.json').read_text());f=m['functions']
names=json.loads((ROOT/'bindings/manual.json').read_text());facade=json.loads((ROOT/'bindings/extra-facade.json').read_text());code=[]
def flags(t,seen=None):
    seen=set(seen or ())
    if t in seen:return 0
    seen.add(t)
    if t in ('ma_node_base','ma_node'):return 2
    if t in ('ma_data_source_base','ma_data_source'):return 1
    fields=m['records'].get(t,{}).get('fields',[])
    return flags(fields[0]['type'],seen) if fields else 0
for name,fn in f.items():
    if not name.endswith('_init_preallocated'):continue
    prefix=name.removesuffix('_init_preallocated');heap=prefix+'_get_heap_size';uninit=prefix+'_uninit'
    if heap not in f or uninit not in f:continue
    params=fn['parameters'];hparams=f[heap]['parameters'];args=[];pnames=[];lines=[];index=0;ok=True
    for i,p in enumerate(params[:-1]):
        t=p['type'];n=p['name'];var='v'+str(i)
        if n=='pHeap':lines.append(f'auto {var}=c.pointer<Memory>(c.arg({index}));');heapvar=var;heapindex=index;args.append(var+'->bytes.data()');pnames.append('heap');index+=1
        elif t=='const ma_allocation_callbacks *':args.append('nullptr')
        elif t.startswith('const ') and t.endswith('_config *'):
            typ=t.replace('const ','').replace(' *','');lines.append(f'auto {var}=c.config<{typ}>(c.arg({index}));');args.append(var);pnames.append('config');index+=1
        elif t.endswith(' *') and t.replace(' *','') in m['records']:
            typ=t.replace(' *','');lines.append(f'auto {var}=c.pointer<{typ}>(c.arg({index}));');args.append(var);pnames.append(n.removeprefix('p').lower());index+=1
        else:ok=False
    if not ok:continue
    typ=params[-1]['type'].replace(' *','');typ='ma_node_base' if typ=='ma_node' else typ;up=f[uninit]['parameters']
    if len(up)>2:continue
    heapargs=args[:len(hparams)-1]
    lines+=['size_t required=0;',f'auto result={heap}('+','.join(heapargs+['&required'])+');',f'if(result!=MA_SUCCESS)return status(result,"object",0);if({heapvar}->bytes.size()<required)throw BindingError("Preallocated heap is too small");',f'if(required && reinterpret_cast<std::uintptr_t>({heapvar}->bytes.data())%16)throw BindingError("Preallocated heap is not aligned");',f'auto object=std::make_unique<{typ}>();result={name}('+','.join(args+['object.get()'])+');',f'Handle h=0;if(result==MA_SUCCESS) {{h=c.adopt<{typ}>(std::move(object),[]({typ}* p){{{uninit}(p'+(',nullptr' if len(up)==2 else '')+');});'+f'c.runtime.registry.inspect(h).capabilities={flags(typ)};}}', 'return status(result,"object",h);']
    code += [f'if(name=="{name}") {{']+lines+['}'];names.append(name);facade[name]=pnames
(ROOT/'native/src/iminiaudio/preallocated.generated.inc').write_text('\n'.join(code)+'\n',newline='\n')
(ROOT/'bindings/manual.json').write_text(json.dumps(sorted(set(names)),indent=2)+'\n',newline='\n')
(ROOT/'bindings/extra-facade.json').write_text(json.dumps(facade,indent=2)+'\n',newline='\n')
print('Preallocated adapters',len(code))
