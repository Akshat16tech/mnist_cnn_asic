import csv, glob, json, os, re, statistics, subprocess, collections
B = 'pnr/openlane/runs/'
RUNS = ('p87_19ns_ring_c40', 'p89_19ns_ring_c40', 'p89_19ns_ring_c40h10')
def wl(block, u):
    tot = 0; prev = None; skip = False
    for tok in re.findall(r'\(([^)]*)\)|\b(NEW|ROUTED|FIXED|COVER|RECT|VIRTUAL)\b', block):
        if tok[1] in ('RECT', 'VIRTUAL'): skip = True; continue
        if tok[1]: prev = None; continue
        if skip: skip = False; continue
        v = tok[0].split()
        if len(v) < 2: continue
        x = prev[0] if v[0] == '*' else int(v[0]); y = prev[1] if v[1] == '*' else int(v[1])
        if prev is not None: tot += abs(x - prev[0]) + abs(y - prev[1])
        prev = (x, y)
    return tot / u
hdr = next(csv.reader(open('forensics/ledger.csv')))
for r in RUNS:
    R = B + r
    print('==', r)
    if not os.path.isfile(R + '/final/metrics.json'): print('  no final/metrics.json'); continue
    m = json.load(open(R + '/final/metrics.json'))
    P = glob.glob(R + '/*-openroad-generatepdn/*.log')
    if P:
        t = open(P[0]).read(); print('  pdn: PDN-0110', t.count('PDN-0110'), 'PDN-0178', t.count('PDN-0178'), 'PDN-0179', t.count('PDN-0179'), 'ERROR', t.count('[ERROR'))
    O = '/tmp/s52_' + r + '.csv'
    subprocess.run(['python3', 'forensics/run_ledger.py', R, '--extra-config', ','.join(hdr[15:25]), '-o', O], capture_output=True)
    if os.path.exists(O):
        x = list(csv.DictReader(open(O)))[0]
        print('  ', ' '.join(k + '=' + x.get(k, 'MISSING') for k in ('status', 'stop_step', 'setup_ws_ns', 'hold_ws_ns', 'max_cap_vio', 'max_slew_vio', 'hold_buf_count', 'drt_wirelength_um', 'antenna_nets', 'klayout_drc', 'lvs_errors', 'xor_diff', 'tr_drc', 'tr_drc_iters', 'tr_drc_iter1', 'utilization_stdcell')))
    for k in ('timing__setup__ws', 'timing__hold__ws', 'design__max_cap_violation__count', 'design__max_slew_violation__count'):
        v = {kk.split(':', 1)[1]: m[kk] for kk in m if kk.startswith(k + '__corner:')}
        print('  ', k, ' '.join(a + '=' + str(round(b, 4) if isinstance(b, float) else b) for a, b in sorted(v.items())))
    print('   route drc per iter', [m[k] for k in sorted((k for k in m if k.startswith('route__drc_errors__iter:')), key=lambda s: int(s.split(':')[1]))])
    cdir = glob.glob(R + '/56-openroad-stapostpnr/max_ss*')
    if cdir:
        cdir = cdir[0]; sec = None; cnt = collections.Counter(); worst = {}
        for line in open(os.path.join(cdir, 'checks.rpt')):
            s = line.strip().lower()
            if s.startswith('max slew'): sec = 'slew'; continue
            if s.startswith('max cap'): sec = 'cap'; continue
            if s.startswith('max fanout'): sec = 'fanout'; continue
            t = line.split()
            if sec and len(t) >= 4 and '/' in t[0] and 'VIOLATED' in line:
                inst, p = t[0].rsplit('/', 1); p = re.sub(r'\[.*', '', p)
                g = ('SRAM ' + inst.split('.u_sram')[0].replace('\\', '') + ' ' + p) if 'u_sram' in inst else 'logic ' + p
                cnt[(sec, g)] += 1
                if sec == 'cap': worst[g] = max(worst.get(g, 0), float(t[2]))
        for (sec, g), n in sorted(cnt.items()):
            if sec == 'slew' and ('addr0' in g or 'addr1' in g): continue
            print('   ', sec, g, n, ('worst %.5f pF' % worst[g]) if g in worst and sec == 'cap' else '')
        print('    slew on SRAM addr pins:', sum(n for (sec, g), n in cnt.items() if sec == 'slew' and ('addr0' in g or 'addr1' in g)))
        f = os.path.join(cdir, 'max.rpt')
        if os.path.exists(f):
            t = open(f).read(); t = t[:t.index('slack') + 5]
            s = re.search(r'Startpoint: (\S+)', t).group(1); e = re.search(r'Endpoint: (\S+)', t).group(1)
            lc = re.search(r'(-?[\d.]+)\s+(-?[\d.]+)\s+[\^v]\s+' + re.escape(s) + r'/CLK\b', t)
            ce = re.search(r'(-?[\d.]+)\s+(-?[\d.]+)\s+[\^v]\s+' + re.escape(e) + r'/CLK\b', t[t.rindex('clock clk', 0, t.index('data required time')):])
            arr = float(re.search(r'(-?[\d.]+)\s+data arrival time', t).group(1)); sl = re.search(r'(-?[\d.]+)\s+slack', t).group(1)
            print('   setup path', s, '->', e, 'slack', sl, 'launch CLK', lc.group(2) if lc else '?', 'data part', round(arr - float(lc.group(2)), 4) if lc else '?', 'capture CLK', ce.group(2) if ce else '?')
    d = glob.glob(R + '/final/def/*.def')
    if d:
        u = 1000; inn = False; buf = []; per = {}; total = 0.0
        for line in open(d[0]):
            if line.startswith('UNITS DISTANCE'): u = int(line.split()[3])
            if line.startswith('NETS'): inn = True; continue
            if line.startswith('END NETS'): break
            if not inn: continue
            if line.lstrip().startswith('- ') and not buf: buf = [line]
            elif buf: buf.append(line)
            if buf and line.rstrip().endswith(';'):
                blk = ''.join(buf); buf = []
                if '+ ROUTED' not in blk: continue
                L = wl(blk.split('+ ROUTED', 1)[1], u); total += L
                mm = re.search(r'\(\s*(\S+u_sram)\s+dout1', blk)
                if mm: per.setdefault(mm.group(1).replace('\\', '').split('.u_sram')[0], []).append(L)
        ref = m.get('route__wirelength', 0); ok = bool(ref) and abs(total - float(ref)) <= 0.01 * float(ref)
        print('   wire parse total', round(total), 'vs route__wirelength', ref, 'GATE', 'ok' if ok else 'FAIL')
        if ok:
            fb = [k for k in sorted(per) if 'feat' in k]
            print('   feature dout1 median', ' '.join('%s:%.1f' % (k[-2], statistics.median(per[k])) for k in fb), '| worst', round(max(max(per[k]) for k in fb), 1), 'um')
