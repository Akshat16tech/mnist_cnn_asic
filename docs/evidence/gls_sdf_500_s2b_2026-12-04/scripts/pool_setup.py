# pool_setup.py: builds ~/s_v11b/pool/queue.txt and claims for images in progress.
# Read-only on result.csv; writes only under ~/s_v11b/pool/ (must not exist yet).
import csv, os, re, sys
B = os.path.expanduser('~/s_v11b'); os.chdir(B)
P = os.path.join(B, 'pool'); K = os.path.join(P, 'claims')
if os.path.exists(P):
    sys.exit('STOP: pool/ exists')
CORNERS = ['max_ss_100C_1v60', 'min_ff_n40C_1v95']
SKIP = {('min_ff_n40C_1v95', 180)}
done = {c: set() for c in CORNERS}; tvbad = []; rows = 0
for r in csv.reader(open('result.csv')):
    if len(r) < 9 or not r[0].startswith('sdf:') or not r[0].endswith('@15.5'):
        continue
    c = r[0][4:-5]
    if c not in done:
        continue
    rows += 1
    m = re.search(r'image=(\d+) ', r[8])
    if m and ' MATCH ' in r[8]:
        done[c].add(int(m.group(1)))
        if r[7] != '0':
            tvbad.append((c, m.group(1), r[7]))
print('rows at 15.5:', rows)
for c in CORNERS:
    print('unique MATCH', c, len(done[c]))
print('MATCH rows with violations > 0:', len(tvbad), tvbad[:5])
running = []
for pid in os.listdir('/proc'):
    if not pid.isdigit():
        continue
    try:
        cmd = open('/proc/%s/cmdline' % pid, 'rb').read().split(b'\0')
        if not any(x.endswith(b'v11c.sh') for x in cmd):
            continue
        env = dict(x.split(b'=', 1) for x in open('/proc/%s/environ' % pid, 'rb').read().split(b'\0') if b'=' in x)
    except OSError:
        continue
    c = env.get(b'CORNER', b'').decode(); f = env.get(b'FIRST', b'').decode(); l = env.get(b'LAST', b'').decode()
    if c not in CORNERS or not f.isdigit() or f != l:
        sys.exit('STOP: v11c.sh pid %s has CORNER=%s FIRST=%s LAST=%s' % (pid, c, f, l))
    running.append((c, int(f), pid))
print('in progress:', sorted(running))
if len(running) != 4:
    sys.exit('STOP: expected 4 images in progress, found %d' % len(running))
exp = {}
for line in open('expected.txt'):
    t = line.split()
    if len(t) >= 3 and t[0].isdigit():
        exp[int(t[0])] = t[2]
run = {(c, i) for c, i, _ in running}
queue = []
for c in CORNERS:
    for i in range(500):
        if i in done[c] or (c, i) in SKIP or (c, i) in run:
            continue
        if i not in exp or not os.path.isfile('pixels_%d.hex' % i):
            sys.exit('STOP: image %d has no expected label or pixels file' % i)
        queue.append((c, i))
for c in CORNERS:
    q = [i for cc, i in queue if cc == c]
    print('queue', c, len(q), q)
os.makedirs(K)
for c, i, _ in running:
    os.mkdir(os.path.join(K, '%s_%d' % (c, i)))
with open(os.path.join(P, 'queue.txt'), 'w') as fh:
    for c, i in queue:
        fh.write('%s %d\n' % (c, i))
print('wrote pool/queue.txt with', len(queue), 'lines and', len(running), 'claims')
