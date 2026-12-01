"""G11: accumulator, product and requantizer ranges over the MNIST test images,
from the committed bit-exact model (model/full_golden_model.py, imported, not edited).
Raw accumulators are recomputed here with numpy in the model's layer order; the
first --verify images are checked bit-exact against the model's own
conv2d_multi_in and fc_layer, and every digit against the model's predict().
DATA is a file of label + 784 INT8 pixels per line, or MNIST: the raw t10k images through
common/mnist_input.py (load_mnist, quantize_pixel) exactly as tb/test_top/test_real_mnist.py
line 172 does, with every digit checked against --pred (index,label,int8).
Usage: g11_acc.py REPO DATA OUT_JSON [--limit N] [--verify N] [--pred CSV.GZ]"""
import gzip
import sys, os, json, re, argparse, importlib.util
import numpy as np
from numpy.lib.stride_tricks import sliding_window_view as swv

ap = argparse.ArgumentParser()
ap.add_argument('repo'); ap.add_argument('data'); ap.add_argument('out')
ap.add_argument('--limit', type=int, default=0); ap.add_argument('--verify', type=int, default=200)
ap.add_argument('--pred', default='')
a = ap.parse_args()
spec = importlib.util.spec_from_file_location('gm', os.path.join(a.repo, 'model', 'full_golden_model.py'))
gm = importlib.util.module_from_spec(spec); spec.loader.exec_module(gm)
p = gm.load_params(a.repo)
MULT = {'conv1': gm.MULT_CONV1, 'conv2': gm.MULT_CONV2, 'fc1': gm.MULT_FC1}

def conv_terms(x, w):
    # x (ci,H,W), w (f,ci,3,3) -> products (f,r,c,ci*9) in the model's order ci, ky, kx
    win = swv(x, (3, 3), axis=(1, 2))              # (ci, oh, ow, 3, 3)
    win = np.transpose(win, (1, 2, 0, 3, 4))       # (oh, ow, ci, 3, 3)
    t = win[None] * w[:, None, None]               # (f, oh, ow, ci, 3, 3)
    return t.reshape(t.shape[0], t.shape[1], t.shape[2], -1)

class St:
    def __init__(s): s.v = {}
    def up(s, k, arr):
        lo, hi = int(arr.min()), int(arr.max())
        o = s.v.get(k)
        s.v[k] = (lo, hi) if o is None else (min(o[0], lo), max(o[1], hi))
    def add(s, k, n): s.v[k] = s.v.get(k, 0) + int(n)

S = St()
def layer(name, terms, bias):
    # terms (..., n) products; bias broadcast on the leading output axis
    b = bias.reshape((-1,) + (1,) * (terms.ndim - 1))
    P = np.cumsum(terms, axis=-1)
    acc = P[..., -1] + bias.reshape((-1,) + (1,) * (terms.ndim - 2))
    S.up(name + '.product', terms)
    S.up(name + '.partial_no_bias', P); S.up(name + '.partial_bias_first', P + b)
    S.up(name + '.acc', acc)
    if name in MULT:
        prod = acc.astype(np.int64) * MULT[name]; sc = prod >> 23
        S.up(name + '.rq_prod', prod); S.up(name + '.rq_scaled', sc)
        S.add(name + '.n_out', sc.size); S.add(name + '.clip_hi_gt127', (sc > 127).sum())
        S.add(name + '.eq127_after', (np.minimum(np.maximum(sc, 0), 127) == 127).sum())
        S.add(name + '.zero_from_neg', (sc < 0).sum()); S.add(name + '.zero_exact', (sc == 0).sum())
        return acc, np.clip(sc, 0, 127)
    S.add(name + '.n_out', acc.size)
    return acc, None

if a.data == 'MNIST':
    sys.path.insert(0, a.repo)
    from common.mnist_input import quantize_pixel, load_mnist
    cwd = os.getcwd(); os.chdir(os.path.join(a.repo, 'tb', 'test_top'))
    imgs, labels = load_mnist(10000 if a.limit == 0 else a.limit); os.chdir(cwd)
    N = len(imgs)
    def get(i):
        sp = [q - 256 if q > 127 else q for q in (quantize_pixel(int(b)) for b in imgs[i])]
        return int(labels[i]), np.array(sp, dtype=np.int64).reshape(28, 28)
else:
    lines = [l for l in open(a.data) if l.strip()]
    N = len(lines) if a.limit == 0 else min(a.limit, len(lines))
    def get(i):
        parts = lines[i].split()
        if not len(parts) == 785: raise SystemExit('REFUSE: line %d has %d fields' % (i, len(parts)))
        return int(parts[0]), np.array(parts[1:], dtype=np.int64).reshape(28, 28)
PRED = {}
if a.pred:
    with gzip.open(a.pred, 'rt') as g:
        for r in g:
            r = r.strip().split(',')
            if r and r[0].isdigit(): PRED[int(r[0])] = (int(r[1]), int(r[2]))
correct = mism = 0; ver = 0; pchk = 0; pbad = []
for i in range(N):
    label, px = get(i)
    gm.assert_quantized_domain(px, a.data, i)
    x0 = px[None]
    c1, c1q = layer('conv1', conv_terms(x0, p['conv1_w']), p['conv1_b'])
    pl1 = gm.maxpool2x2(c1q)
    c2, c2q = layer('conv2', conv_terms(pl1, p['conv2_w']), p['conv2_b'])
    pl2 = gm.maxpool2x2(c2q); flat = pl2.flatten().astype(np.int64)
    f1, f1q = layer('fc1', p['fc1_w'] * flat[None], p['fc1_b'])
    f2, _ = layer('fc2', p['fc2_w'] * f1q[None], p['fc2_b'])
    d = int(np.argmax(f2)); correct += (d == label)
    if a.pred:
        pchk += 1
        if not PRED.get(i) == (label, d): pbad.append((i, label, d, PRED.get(i)))
    if i < a.verify:
        ok = (np.array_equal(c1, gm.conv2d_multi_in(x0, p['conv1_w'], p['conv1_b'], 1, 8, 26, 26))
              and np.array_equal(c2, gm.conv2d_multi_in(pl1, p['conv2_w'], p['conv2_b'], 8, 16, 11, 11))
              and np.array_equal(f1, gm.fc_layer(flat, p['fc1_w'], p['fc1_b'], 32, 400))
              and np.array_equal(f2, gm.fc_layer(f1q, p['fc2_w'], p['fc2_b'], 10, 32))
              and d == gm.predict(px, p)[0])
        if not ok: raise SystemExit('REFUSE: image %d differs from the committed model' % i)
        ver += 1

def bits(lo, hi):
    n = 1
    while not (-(1 << (n - 1)) <= lo and hi <= (1 << (n - 1)) - 1): n += 1
    return n

# declared widths, read from the RTL so a moved line is caught
W = [('conv1,conv2', 'acc+', 'rtl/mac/mac_unit.v', 11, 'accumulator'), ('conv1,conv2', 'acc+', 'rtl/mac/mac_unit.v', 23, 's3_acc'),
     ('conv1,conv2', 'acc+', 'rtl/mac/mac_array.v', 31, 'acc_0'), ('conv1,conv2', 'acc', 'rtl/conv/conv_engine.v', 33, 'out_acc_0'),
     ('conv1,conv2', 'acc', 'rtl/control/fsm_controller.v', 57, 'conv_out_0'),
     ('fc1,fc2', 'acc', 'rtl/fc/fc_layer.v', 27, 'out_acc'), ('fc1,fc2', 'acc+', 'rtl/fc/fc_layer.v', 51, 'mac_acc_0'),
     ('fc1,fc2', 'acc', 'rtl/control/fsm_controller.v', 55, 'fc_out_acc'), ('fc2', 'acc', 'rtl/control/fsm_controller.v', 107, 'fc2_buf'),
     ('conv1,conv2,fc1', 'acc', 'rtl/control/fsm_controller.v', 217, 'rq_x_r'),
     ('conv1,conv2,fc1', 'rq_prod', 'rtl/control/fsm_controller.v', 224, 'rq_prod'),
     ('conv1,conv2,fc1', 'rq_prod', 'rtl/control/fsm_controller.v', 219, 'rq_prod_r'),
     ('all', 'product', 'rtl/mac/mac_unit.v', 19, 's2_product')]
rows = []
for lay, q, f, ln, name in W:
    src = open(os.path.join(a.repo, f)).read().split('\n')[ln - 1]
    m = re.search(r'\[(\d+)\s*:\s*0\]', src)
    if not (m and re.search(r'\b%s\b' % name, src) and 'signed' in src):
        raise SystemExit('REFUSE: %s:%d does not declare signed %s' % (f, ln, name))
    rows.append((lay, q, int(m.group(1)) + 1, '%s:%d' % (f, ln), src.strip()))

if pbad: raise SystemExit('REFUSE: %d images differ from %s (index, label, digit, file): %s' % (len(pbad), a.pred, pbad[:5]))
out = {'images': N, 'verified_against_model': ver, 'int8_correct': correct, 'pred_checked': pchk, 'stats': S.v}
L = []
L.append('images %d, verified bit-exact against the committed model on the first %d, INT8 digit equals label on %d' % (N, ver, correct))
L.append('label and digit equal to %s on %d of %d images' % (a.pred or 'no prediction file', pchk, N))
L.append('')
L.append('%-6s %-20s %14s %14s %5s' % ('layer', 'quantity', 'min', 'max', 'bits'))
for lay in ('conv1', 'conv2', 'fc1', 'fc2'):
    for q in ('product', 'partial_no_bias', 'partial_bias_first', 'acc', 'rq_prod', 'rq_scaled'):
        k = lay + '.' + q
        if k in S.v:
            lo, hi = S.v[k]; L.append('%-6s %-20s %14d %14d %5d' % (lay, q, lo, hi, bits(lo, hi)))
L.append('')
L.append('%-6s %10s %10s %12s %12s %12s' % ('layer', 'outputs', '>127', '=127 after', '<0 to 0', '=0'))
for lay in ('conv1', 'conv2', 'fc1'):
    g = lambda q: S.v[lay + '.' + q]
    L.append('%-6s %10d %10d %12d %12d %12d' % (lay, g('n_out'), g('clip_hi_gt127'), g('eq127_after'), g('zero_from_neg'), g('zero_exact')))
L.append('')
L.append('headroom = declared bits - bits needed for the observed range (signed)')
L.append('%-16s %-8s %4s %6s %8s  %s' % ('layers', 'quantity', 'decl', 'need', 'headroom', 'RTL line'))
hr = []
for lay, q, decl, where, src in rows:
    qq = q.rstrip('+')
    ks = [l + '.' + qq for l in ('conv1', 'conv2', 'fc1', 'fc2') if (lay == 'all' or l in lay.split(',')) and (l + '.' + qq) in S.v]
    if q == 'acc+':
        ks += [k.replace('.acc', '.partial_no_bias') for k in ks] + [k.replace('.acc', '.partial_bias_first') for k in ks]
    lo = min(S.v[k][0] for k in ks); hi = max(S.v[k][1] for k in ks); need = bits(lo, hi)
    L.append('%-16s %-8s %4d %6d %8d  %s  %s' % (lay, q, decl, need, decl - need, where, src[:90]))
    hr.append({'layers': lay, 'quantity': q, 'declared': decl, 'needed': need, 'line': where, 'text': src})
out['headroom'] = hr
L.append('')
L.append('acc+ marks the MAC accumulators: their range includes partial sums in the model order (ci, ky, kx for conv; input index for fc), with the bias added first or last; the RTL summation order is not checked here.')
txt = '\n'.join(L); print(txt)
json.dump(out, open(a.out, 'w'), indent=1)
open(os.path.splitext(a.out)[0] + '.txt', 'w').write(txt + '\n')
