"""Channel-map arrays are snapshots; output arrays never expose internal pointers."""
import json
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1];m=json.loads((ROOT/'bindings/types.json').read_text());manual=json.loads((ROOT/'bindings/manual.json').read_text());facade=json.loads((ROOT/'bindings/extra-facade.json').read_text());code=[]
for name,f in m['functions'].items():
 if not name.startswith('ma_channel_map_'):continue
 ps=f['parameters'];args=[];lines=[];names=[];outputs=[];pidx=0;positions={}
 for i,p in enumerate(ps):
  t=p['type'];n=p['name'];v='v'+str(i)
  if t=='ma_channel *':lines.append(f'std::vector<ma_channel> {v}(MA_MAX_CHANNELS);');args.append(v+'.data()');outputs.append(('channelMap',v));continue
  if t=='ma_uint32 *':lines.append(f'ma_uint32 {v}=0;');args.append('&'+v);outputs.append(('channelIndex',v));continue
  if n in ('channelMapCap','channelMapCapOut'):args.append('MA_MAX_CHANNELS');continue
  if t=='char *':lines.append(f'char {v}[2048]{{}};');args.append(v);outputs.append(('text',v));continue
  if n=='bufferCap':args.append('2048');continue
  names.append(n.removeprefix('p')[:1].lower()+n.removeprefix('p')[1:]);positions[n]=pidx
  if t=='const ma_channel *':
   lines.append(f'auto {v}=channel_map(c.arg({pidx}));');args.append(v+'.empty()?nullptr:'+v+'.data()')
  else:
   lines.append(f'auto {v}=c.arg({pidx}).number<{t}>();');args.append(v)
   if n in ('channels','channelCount'):lines.append(f'if({v}>MA_MAX_CHANNELS)throw BindingError("Channel count exceeds maximum");')
  pidx+=1
 for i,p in enumerate(ps):
  if p['type']=='const ma_channel *':
   count=next(('v'+str(j) for j,x in enumerate(ps) if x['name'] in ('channels','channelCount')),None)
   if count:lines.append(f'if(!v{i}.empty() && v{i}.size()<{count})throw BindingError("Channel map too short");')
 call=name+'('+','.join(args)+')'
 if f['return']=='void':lines.append(call+';')
 else:lines.append('auto result='+call+';')
 if outputs:
  fields=[]
  if f['return']!='void':fields.append('{"result",result}')
  for key,v in outputs:
   if key=='channelMap':
    count=next(('v'+str(j) for j,x in enumerate(ps) if x['name'] in ('channels','channelCount')),'0')
    lines.append(f'Value::Array output;for(size_t i=0;i<{count};++i)output.push_back({v}[i]);');fields.append('{"channelMap",std::move(output)}')
   else:fields.append('{"'+key+'",'+v+'}')
  lines.append('return Value::Object{'+','.join(fields)+'};')
 else:lines.append('return {};' if f['return']=='void' else 'return result;')
 code+=[f'if(name=="{name}") {{if(c.args.size()!={len(names)})throw BindingError("Argument count mismatch");']+lines+['}'];manual.append(name);facade[name]=names
(ROOT/'native/src/iminiaudio/channels.generated.inc').write_text('\n'.join(code)+'\n',newline='\n')
(ROOT/'bindings/manual.json').write_text(json.dumps(sorted(set(manual)),indent=2)+'\n',newline='\n');(ROOT/'bindings/extra-facade.json').write_text(json.dumps(facade,indent=2)+'\n',newline='\n')
