"""Parse the body.tcl logs (MDBU, MINST, MNET, MSLK, MALL lines) of a max_ss and a min_ff run into per_macro.csv,
macro_nets.csv and summary.txt. Usage: parse_macro.py max_ss.log min_ff.log outdir"""
import re, sys
from collections import defaultdict
mx, mn, out = sys.argv[1:4]
def lines(p): return [l.split() for l in open(p, errors='replace') if l.startswith('M')]
def nm(s): return s.replace('\\', '')
L = lines(mx); dbu = float([l[1] for l in L if l[0] == 'MDBU'][0])
inst = {}; order = []; nets = []
for l in L:
    if l[0] == 'MINST':
        n = nm(l[1]); inst[n] = (int(l[2]), int(l[3]), l[6]); order.append(n)
    elif l[0] == 'MNET':
        nets.append((nm(l[1]), l[2], l[3], int(l[4]) / dbu, (int(l[5]) / dbu) if int(l[5]) >= 0 else None, int(l[6])))
def slk(p):
    d = {}
    for l in lines(p):
        if l[0] == 'MSLK': d[(nm(l[1]), l[2])] = l[3]
        if l[0] == 'MALL': d[('ALL', l[1])] = l[2]
    return d
S, H = slk(mx), slk(mn)
with open(out + '/macro_nets.csv', 'w') as f:
    f.write('macro,pin,net,hpwl_um,routed_um,terms\n')
    for m, pin, net, hp, rl, nt in nets: f.write('%s,%s,%s,%.1f,%s,%d\n' % (m, pin, net, hp, '%.1f' % rl if rl is not None else 'NA', nt))
with open(out + '/per_macro.csv', 'w') as f:
    f.write('macro,x_um,y_um,orient,nets,hpwl_um,routed_nets,routed_um,max_net_um,setup_from_ss,setup_to_ss,hold_from_ff,hold_to_ff\n')
    for m in sorted(order):
        e = [n for n in nets if n[0] == m]; r = [n[4] for n in e if n[4] is not None]
        f.write('%s,%d,%d,%s,%d,%d,%d,%d,%d,%s,%s,%s,%s\n' % (m, round(inst[m][0] / dbu), round(inst[m][1] / dbu), inst[m][2], len(e), round(sum(n[3] for n in e)), len(r), round(sum(r)), round(max(r)) if r else 0,
                S.get((m, 'setup_from'), 'NA'), S.get((m, 'setup_to'), 'NA'), H.get((m, 'hold_from'), 'NA'), H.get((m, 'hold_to'), 'NA')))
def grp(pin): return re.sub(r'[0-9]*(\[.*)?$', '', pin)
D = {}
for m, pin, net, hp, rl, nt in nets:
    d = D.setdefault(net, {'hp': round(hp, 1), 'rl': round(rl, 1) if rl is not None else None, 'nt': nt, 'macros': set(), 'groups': set()}); d['macros'].add(m); d['groups'].add(grp(pin))
G = defaultdict(list)
for net, d in D.items(): G['+'.join(sorted(d['groups']))].append((net, d))
tot = sum(d['rl'] or 0 for d in D.values())
s = ['pin-net entries %d (per macro pin); distinct nets %d; nets touching 2+ macros %d (max %d macros); nets touching 2+ pin groups %d' % (len(nets), len(D), sum(1 for d in D.values() if len(d['macros']) > 1), max(len(d['macros']) for d in D.values()), sum(1 for d in D.values() if len(d['groups']) > 1)),
     'distinct-net routed length %d um (HPWL %d um)' % (round(tot), round(sum(d['hp'] for d in D.values())))]
for g, v in sorted(G.items(), key=lambda kv: -sum(d['rl'] or 0 for n, d in kv[1])):
    r = sum(d['rl'] or 0 for n, d in v)
    s.append('group %-12s distinct nets %3d, routed %7d um (%4.1f %%), mean %5d um, max terms %d' % (g, len(v), round(r), 100 * r / tot, round(r / len(v)), max(d['nt'] for n, d in v)))
top = sorted(D.items(), key=lambda kv: -(kv[1]['rl'] or 0))[:4]
s.append('longest distinct nets: ' + '; '.join('%s %d um, %d terms, %d macros, %s' % (n, round(d['rl'] or 0), d['nt'], len(d['macros']), '+'.join(sorted(d['groups']))) for n, d in top))
def worst(T, k): v = [(float(T[(m, k)]), m) for m in order if T.get((m, k), 'none') not in ('none', 'NA')]; return min(v) if v else (float('nan'), '-')
for lab, T, k in (('worst setup from SRAM (max_ss)', S, 'setup_from'), ('worst setup into SRAM (max_ss)', S, 'setup_to'), ('worst hold from SRAM (min_ff)', H, 'hold_from'), ('worst hold into SRAM (min_ff)', H, 'hold_to')):
    v, m = worst(T, k); s.append('%s %.6f ns at %s' % (lab, v, m))
s.append('control: whole-design max_ss setup %s, min_ff hold %s' % (S.get(('ALL', 'setup'), 'NA'), H.get(('ALL', 'hold'), 'NA')))
open(out + '/summary.txt', 'w').write('\n'.join(s) + '\n'); print('\n'.join(s))
