"""Explicit extent policies for the public sample-processing helper families."""
import json,re
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1];meta=json.loads((ROOT/'bindings/types.json').read_text());func=meta['functions']
manual=json.loads((ROOT/'bindings/manual.json').read_text());facade=json.loads((ROOT/'bindings/extra-facade.json').read_text());code=[]
for name,f in sorted(func.items()):
 if not (name.startswith(('ma_apply_volume_','ma_copy_and_apply_','ma_clip_')) or name in ('ma_blend_f32','ma_mix_pcm_frames_f32','ma_convert_pcm_frames_format','ma_convert_frames','ma_convert_frames_ex','ma_interleave_pcm_frames','ma_deinterleave_pcm_frames')):continue
 ps=f['parameters'];params=[p['name'][1:2].lower()+p['name'][2:] if p['name'].startswith('p') and len(p['name'])>1 and p['name'][1].isupper() else p['name'] for p in ps];lines=[];args=[]
 if name in ('ma_interleave_pcm_frames','ma_deinterleave_pcm_frames'):
  lines=['auto format=c.arg(0).number<ma_format>();auto channels=c.arg(1).number<ma_uint32>();auto count=c.arg(2).number<ma_uint64>();if(channels>MA_MAX_CHANNELS)throw BindingError("Too many channels");']
  if name=='ma_interleave_pcm_frames':
   lines+=['const auto& array=c.arg(3).array();if(array.size()!=channels)throw BindingError("Channel buffer count mismatch");std::vector<const void*> channelsIn;for(const auto& v:array)channelsIn.push_back(pcm(c,v,count,format,1).data);auto output=pcm(c,c.arg(4),count,format,channels);','ma_interleave_pcm_frames(format,channels,count,channelsIn.data(),output.data);return {};']
  else:lines+=['auto input=pcm(c,c.arg(3),count,format,channels);const auto& array=c.arg(4).array();if(array.size()!=channels)throw BindingError("Channel buffer count mismatch");std::vector<void*> channelsOut;for(const auto& v:array)channelsOut.push_back(pcm(c,v,count,format,1).data);','ma_deinterleave_pcm_frames(format,channels,count,input.data,channelsOut.data());return {};']
 else:
  positions={p['name']:i for i,p in enumerate(ps)}
  countname=next((n for n in ('sampleCount','frameCount','count','channels','frameCountOut') if n in positions),None)
  if not countname:continue
  count='v'+str(positions[countname]);channel='v'+str(positions['channels']) if countname=='frameCount' and 'channels' in positions else '1'
  fixed=re.search(r'_(u8|s16|s24|s32|f32)$',name);format='ma_format_'+fixed[1] if fixed else ('v'+str(positions['format']) if 'format' in positions else None)
  # The clip helper input sample types can be wider than its output format.
  for i,p in enumerate(ps):
   t=p['type'];var='v'+str(i)
   if '*' not in t:
    lines.append(f'auto {var}=c.arg({i}).number<{t}>();');args.append(var)
   elif t=='const ma_data_converter_config *':
    lines.append(f'auto {var}=c.config<ma_data_converter_config>(c.arg({i}));if(!{var})throw BindingError("Converter config required");');args.append(var)
   else:args.append(f'reinterpret_cast<{t}>({var}.data)')
  for i,p in enumerate(ps):
   if '*' not in p['type'] or p['type']=='const ma_data_converter_config *':continue
   var='v'+str(i);fmt=format;ch=channel;extent=count
   if name=='ma_convert_frames':
    suffix='Out' if p['name']=='pOut' else 'In';fmt='v'+str(positions['format'+suffix]);ch='v'+str(positions['channels'+suffix]);extent='v'+str(positions['frameCount'+suffix])
   elif name=='ma_convert_frames_ex':
    suffix='Out' if p['name']=='pOut' else 'In';fmt='v4->format'+suffix;ch='v4->channels'+suffix;extent='v'+str(positions['frameCount'+suffix])
   elif name=='ma_convert_pcm_frames_format':fmt='v1' if p['name']=='pOut' else 'v3'
   if p['name']=='pChannelGains':fmt='ma_format_f32';extent='v'+str(positions['channels']);ch='1'
   if fmt is None:break
   if name.startswith(('ma_clip_samples_','ma_copy_and_apply_volume_and_clip_samples_')) and p['name']=='pSrc':
    width={'const ma_int16 *':2,'const ma_int32 *':4,'const ma_int64 *':8,'const float *':4}[p['type']]
    lines.append(f'auto {var}=c.buffer(c.arg({i}),checked_bytes({extent},{ch},{width}));if(reinterpret_cast<std::uintptr_t>({var}.data)%{width})throw BindingError("Unaligned sample input");')
   else:lines.append(f'auto {var}=pcm(c,c.arg({i}),{extent},{fmt},{ch});')
  else:
   call=name+'('+','.join(args)+')';lines.append(call+';return {};' if f['return']=='void' else 'return '+call+';')
   code += [f'if(name=="{name}") {{if(c.args.size()!={len(params)})throw BindingError("Argument count mismatch");']+lines+['}'];manual.append(name);facade[name]=params
   continue
  continue
 code += [f'if(name=="{name}") {{if(c.args.size()!={len(params)})throw BindingError("Argument count mismatch");']+lines+['}'];manual.append(name);facade[name]=params
(ROOT/'native/src/iminiaudio/samples.generated.inc').write_text('\n'.join(code)+'\n',newline='\n')
(ROOT/'bindings/manual.json').write_text(json.dumps(sorted(set(manual)),indent=2)+'\n',newline='\n');(ROOT/'bindings/extra-facade.json').write_text(json.dumps(facade,indent=2)+'\n',newline='\n')
print('Sample helpers',sum(1 for x in code if x.startswith('if(name')))
