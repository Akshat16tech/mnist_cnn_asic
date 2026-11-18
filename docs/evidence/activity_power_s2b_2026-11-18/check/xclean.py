import sys
src, dst = sys.argv[1], sys.argv[2]
last = {}
fixed = 0
dropped = 0
kept = 0
fo = open(dst, 'w')
f = open(src, errors='replace')
for l in f:
    fo.write(l)
    if l.startswith('$enddefinitions'):
        break
for l in f:
    c = l[:1]
    if c in ('0', '1'):
        k = l[1:].strip()
        if last.get(k) == c:
            dropped += 1
            continue
        last[k] = c
        kept += 1
        fo.write(l)
    elif c in ('x', 'X', 'z', 'Z'):
        k = l[1:].strip()
        if k in last:
            fixed += 1
            continue
        fo.write(l)
    else:
        fo.write(l)
fo.close()
print('x/z changes removed', fixed, '| repeat 0/1 changes dropped', dropped, '| 0/1 changes kept', kept)
