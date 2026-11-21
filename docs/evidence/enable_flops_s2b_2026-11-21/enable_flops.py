import json, sys
d = json.load(open(sys.argv[1]))
m = d.get('design', d.get('modules', {})); m = m if 'num_cells_by_type' in m else next(iter(m.values()))
t = {k: v for k, v in m['num_cells_by_type'].items() if 'DFF' in k}
en = sum(v for k, v in t.items() if 'E_' in k); tot = sum(t.values())
for k, v in sorted(t.items()): print(k, v)
print(f"enable flops {en} of {tot} = {100*en/tot:.1f} %; without enable {tot-en}")
