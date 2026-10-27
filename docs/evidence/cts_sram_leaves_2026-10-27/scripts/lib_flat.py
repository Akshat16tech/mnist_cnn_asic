"""Count the Liberty tables whose rows are all the same, i.e. flat along index_1.
    python3 lib_flat.py LIB
"""
import re, sys
t = open(sys.argv[1]).read()
blocks = re.findall(r'values\(([^;]*)\);', t)
rows = [{r.strip(' "\\\n\t') for r in b.split('",')} for b in blocks]
flat = sum(1 for r in rows if len(r) == 1)
print("lib", sys.argv[1].split("/")[-1])
print("tables", len(blocks), "flat along index_1", flat)
for i, r in enumerate(rows):
    if len(r) != 1: print("not flat: table", i)
