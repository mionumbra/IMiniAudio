"""Low-level ring-buffer leases and distinct Windows synchronization handle domains."""
import json
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1];m=json.loads((ROOT/'bindings/types.json').read_text());f=m['functions'];manual=json.loads((ROOT/'bindings/manual.json').read_text());fac=json.loads((ROOT/'bindings/extra-facade.json').read_text());code=['#include "runtime.hpp"','namespace ima {','struct Lease {Handle handle=0;std::uint64_t count=0;};', 'template<class T,int Tag> struct Sync {T value{};};','Value control_call(Call& c,std::string_view name,bool& handled){handled=true;']
for prefix,typ,unit in [('ma_rb','ma_rb','size_t'),('ma_pcm_rb','ma_pcm_rb','ma_uint32')]:
 for name,fn in sorted(f.items()):
  if not name.startswith(prefix+'_'):continue
  suffix=name[len(prefix)+1:];params=[];body=[]
  if suffix in ('init','init_ex'):
   params=['format','channels','capacity'] if prefix=='ma_pcm_rb' else ['capacity'];initargs=[]
   if prefix=='ma_pcm_rb':initargs=['c.arg(0).number<ma_format>()','c.arg(1).number<ma_uint32>()'];index=2
   else:index=0
   if suffix=='init_ex':params=params[:-1]+['subbufferSize','subbufferCount','subbufferStride'];num=3
   else:num=1
   initargs += [f'c.arg({index+i}).number<{unit}>()' for i in range(num)]
   params+=['memory'];memindex=len(params)-1
   sizeexpr=f'c.arg({index}).number<std::size_t>()'
   if suffix=='init_ex':sizeexpr=f'checked_bytes(c.arg({index+1}).number<std::size_t>(),1,c.arg({index+2}).number<std::size_t>())'
   if prefix=='ma_pcm_rb':sizeexpr=f'checked_bytes({sizeexpr},c.arg(1).number<ma_uint32>(),ma_get_bytes_per_sample(c.arg(0).number<ma_format>()))'
   body=[f'auto object=std::make_unique<{typ}>();auto memory=c.pointer<Memory>(c.arg({memindex}),true);',f'auto required={sizeexpr};if(memory && memory->bytes.size()<required)throw BindingError("Ring backing allocation too small");',f'auto result={name}('+','.join(initargs+['memory?memory->bytes.data():nullptr','nullptr','object.get()'])+');Handle h=0;',f'if(result==MA_SUCCESS) {{h=c.adopt<{typ}>(std::move(object),[]({typ}* p){{{prefix}_uninit(p);}});c.runtime.registry.inspect(h).capabilities={1 if prefix=='ma_pcm_rb' else 0};}}return status(result,"ringBuffer",h);']
  elif suffix=='uninit':params=['ringBuffer'];body=[f'c.pointer<{typ}>(c.arg(0));c.runtime.registry.release(c.arg(0).number<Handle>());return {{}};']
  elif suffix.startswith('acquire_'):
   mode=suffix.removeprefix('acquire_');params=['ringBuffer','count'];stride='ma_get_bytes_per_frame(p->format,p->channels)' if prefix=='ma_pcm_rb' else '1'
   body=[f'auto p=c.pointer<{typ}>(c.arg(0));auto owner=c.arg(0).number<Handle>();auto& entry=c.runtime.registry.inspect(owner);auto& slot=entry.attachments["{mode}Lease"];if(slot)throw BindingError("Ring endpoint already acquired");',f'auto count=c.arg(1).number<{unit}>();void* data=nullptr;auto result={name}(p,&count,&data);Handle h=0;',f'if(result==MA_SUCCESS && count){{h=c.adopt<View>(std::make_unique<View>(View{{data,checked_bytes(count,1,{stride}),{str(mode=="write").lower()},true}}),{{}});auto lease=std::make_shared<Lease>();lease->handle=h;lease->count=count;slot=lease;}}return Value::Object{{{{"result",result}},{{"memory",h}},{{"count",count}}}};']
  elif suffix.startswith('commit_'):
   mode=suffix.removeprefix('commit_');params=['ringBuffer','count'];body=[f'auto p=c.pointer<{typ}>(c.arg(0));auto count=c.arg(1).number<{unit}>();auto& attachments=c.runtime.registry.inspect(c.arg(0).number<Handle>()).attachments;auto it=attachments.find("{mode}Lease");if(it==attachments.end() || !it->second)throw BindingError("Ring endpoint was not acquired");auto lease=std::static_pointer_cast<Lease>(it->second);if(count>lease->count)throw BindingError("Commit exceeds acquired range");',f'auto result={name}(p,count);if(result==MA_SUCCESS){{c.runtime.registry.release(lease->handle);attachments.erase(it);}}return result;']
  elif suffix=='get_subbuffer_ptr':continue
  else:
   params=['ringBuffer'];args=['p'];body=[f'auto p=c.pointer<{typ}>(c.arg(0));']
   if suffix in ('reset','seek_read','seek_write'):
    body+=['auto& attachments=c.runtime.registry.inspect(c.arg(0).number<Handle>()).attachments;if((attachments.count("readLease") && attachments.at("readLease")) || (attachments.count("writeLease") && attachments.at("writeLease")))throw BindingError("Cannot move ring cursors during a lease");']
   for i,param in enumerate(fn['parameters'][1:],1):
    if '*' in param['type']:break
    params.append(param['name']);args.append(f'c.arg({i}).number<{param["type"]}>()')
   else:
    call=name+'('+','.join(args)+')';body.append(call+';return {};' if fn['return']=='void' else 'return '+call+';')
    code+=[f'if(name=="{name}"){{']+body+['}'];fac[name]=params;manual.append(name)
   continue
  code+=[f'if(name=="{name}"){{']+body+['}'];fac[name]=params;manual.append(name)
# Windows aliases all three primitives to HANDLE; wrap them to preserve domain checks.
for tag,prefix in enumerate(['ma_mutex','ma_event','ma_semaphore'],1):
 typ=f'Sync<{prefix},{tag}>'
 for name,fn in f.items():
  if not name.startswith(prefix+'_'):continue
  suffix=name[len(prefix)+1:];params=[];body=[]
  if suffix=='init':
   if prefix=='ma_semaphore':params=['initialValue'];args='c.arg(0).number<int>(),'
   else:args=''
   body=[f'auto object=std::make_unique<{typ}>();auto result={name}({args}&object->value);Handle h=0;if(result==MA_SUCCESS)h=c.adopt<{typ}>(std::move(object),[]({typ}* p){{{prefix}_uninit(&p->value);}});return status(result,"object",h);']
  elif suffix=='uninit':params=['object'];body=[f'c.pointer<{typ}>(c.arg(0));c.runtime.registry.release(c.arg(0).number<Handle>());return {{}};']
  else:
   params=['object'];args=['&p->value'];body=[f'auto p=c.pointer<{typ}>(c.arg(0));']
   for i,p in enumerate(fn['parameters'][1:],1):params.append(p['name']);args.append(f'c.arg({i}).number<{p["type"]}>()')
   call=name+'('+','.join(args)+')';body.append(call+';return {};' if fn['return']=='void' else 'return '+call+';')
  code+=[f'if(name=="{name}"){{']+body+['}'];fac[name]=params;manual.append(name)
code+=['handled=false;return {};','}','}'];(ROOT/'native/src/iminiaudio/control.generated.cpp').write_text('\n'.join(code)+'\n',newline='\n')
(ROOT/'bindings/manual.json').write_text(json.dumps(sorted(set(manual)),indent=2)+'\n',newline='\n');(ROOT/'bindings/extra-facade.json').write_text(json.dumps(fac,indent=2)+'\n',newline='\n')
