import json, sys
c = json.load(open(sys.argv[1])); r = json.load(open(sys.argv[2]))
diff = [(k, str(v)[:70], str(r[k])[:70]) for k, v in c.items() if k in r and not str(r[k]) == str(v)]
miss = [k for k in c if k not in r]
print(f"config keys {len(c)}  differ {len(diff)}  not read by the flow {len(miss)}")
for d in diff: print("DIFF", *d)
print("NOT READ", miss)
for k in ('MAX_CAP_VIOLATION_CORNERS', 'RUN_MAGIC_DRC', 'DRT_THREADS', 'STA_THREADS', 'KLAYOUT_DRC_THREADS'): print(k, c.get(k, '-'), '->', r.get(k, '-'))
