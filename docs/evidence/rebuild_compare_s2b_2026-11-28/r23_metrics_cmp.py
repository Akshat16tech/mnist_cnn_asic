import sys, os, json, re
def last(run):
    ds = sorted(d for d in os.listdir(run) if d[:2].isdigit() and os.path.isfile(os.path.join(run, d, 'state_out.json')))
    return ds[-1], json.load(open(os.path.join(run, ds[-1], 'state_out.json'))).get('metrics', {})
(na, n), (ia, i) = last(sys.argv[1]), last(sys.argv[2])
keys = sorted(set(n) | set(i)); rows = []
for k in keys:
    a, b = n.get(k, 'absent'), i.get(k, 'absent'); same = a == b
    d = ''
    if not same and isinstance(a, (int, float)) and isinstance(b, (int, float)): d = '%.6g' % (b - a)
    rows.append((k, a, b, 'equal' if same else 'differs', d))
with open(sys.argv[3], 'w') as o:
    o.write('metric\tnative\timage\tstatus\tdelta\n')
    for r in rows: o.write('\t'.join(str(x) for x in r) + '\n')
print('native last step', na, '| image last step', ia, '| metrics', len(keys), 'equal', sum(1 for r in rows if r[3] == 'equal'), 'differ', sum(1 for r in rows if r[3] == 'differs'))
pat = re.compile(r'lvs|drc|antenna|timing__(setup|hold)__(ws|tns)(__corner:(nom_tt|max_ss|min_ff)_\w+)?$|design__instance__count$|route__wirelength$|ir__drop__worst|max_slew_violation__count$|max_cap_violation__count$|max_fanout_violation__count$')
for r in rows:
    if pat.search(r[0]): print('%-62s %-14s %-14s %s %s' % (r[0][:62], str(r[1])[:14], str(r[2])[:14], r[3], r[4]))
