"""Inventory coverage and static test references; references are not pass receipts."""
import json,re
from pathlib import Path
ROOT=Path(__file__).resolve().parents[1]
def main():
    rows=json.loads((ROOT/'bindings/coverage.json').read_text());rows=rows['functions'] if isinstance(rows,dict) else rows
    host='\n'.join(p.read_text() for p in (ROOT/'tests/native').glob('*.cpp'))
    runner=(ROOT/'tests/gml/Create_0.gml').read_text()
    references={}
    for row in rows:
        name=row['upstream'];refs=[]
        if '"'+name+'"' in host:refs.append('host source')
        if re.search(r'\bi'+name+r'\s*\(',runner):refs.append('Runner source')
        references[name]=refs
    text=['# API coverage','', 'Pinned upstream: miniaudio 0.11.26. Public declaration inventory: '+str(len(rows))+'.','',
          'An adapted declaration means a callable adapter exists. Compilation, a test reference, a passing representative suite, and real-device evidence are separate claims. Native providers require compiled C++ implementations and are not synchronous GML callbacks. Allocator arguments omitted from facades select library defaults.','',
          'Host/Runner columns below identify static references in test sources; successful runs are recorded in `../handover/current/status.md`. No per-function pass is inferred for uncalled adapters.','',
          '| Adapter | Count |','|---|---:|']
    for kind in ('generated','manual'):text.append('| '+kind+' | '+str(sum(x['adapter']==kind for x in rows))+' |')
    text+=['','| Upstream | Adapter | Test source references |','|---|---|---|']
    for row in rows:text.append('| `'+row['upstream']+'` | '+str(row['adapter'])+' | '+', '.join(references[row['upstream']])+' |')
    (ROOT/'docs/generated/coverage.md').write_text('\n'.join(text)+'\n',newline='\n')
    print('Inventory',len(rows),'adapters; host references',sum('host source' in x for x in references.values()),'; Runner references',sum('Runner source' in x for x in references.values()))
if __name__=='__main__':main()
