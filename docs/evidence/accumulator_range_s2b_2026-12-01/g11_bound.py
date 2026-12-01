"""G11 worst-case accumulator bound from the committed weights and biases (no simulation).
For every output: bound = sum over its inputs of |w| * A_max + |bias|. The bound holds for
every partial sum in any summation order, with the bias added at any point.
A_max: conv1 input = the largest pixel magnitude (run once with 128, any signed byte the host
can write, and once with 127, the top of the quantizer range); conv2, fc1, fc2 inputs = 127,
the top of the ReLU clip. Usage: g11_bound.py REPO OUT_TXT"""
import sys, os, importlib.util
import numpy as np
repo, outp = sys.argv[1], sys.argv[2]
spec = importlib.util.spec_from_file_location('gm', os.path.join(repo, 'model', 'full_golden_model.py'))
gm = importlib.util.module_from_spec(spec); spec.loader.exec_module(gm)
p = gm.load_params(repo)
MULT = {'conv1': gm.MULT_CONV1, 'conv2': gm.MULT_CONV2, 'fc1': gm.MULT_FC1}

def bits(lo, hi):
    n = 1
    while not (-(1 << (n - 1)) <= lo and hi <= (1 << (n - 1)) - 1): n += 1
    return n

rows = []
for name, amax in (('conv1', 128), ('conv1', 127), ('conv2', 127), ('fc1', 127), ('fc2', 127)):
    w = p[name + '_w']; b = p[name + '_b']
    wa = np.abs(w.reshape(w.shape[0], -1)).astype(np.int64)
    bound = wa.sum(axis=1) * amax + np.abs(b)
    k = int(np.argmax(bound)); B = int(bound[k])
    pmax = int(wa.max()) * amax
    r = {'layer': name, 'A_max': amax, 'inputs': wa.shape[1], 'outputs': wa.shape[0], 'max_abs_w': int(wa.max()),
         'max_abs_bias': int(np.abs(b).max()), 'bound': B, 'at_output': k, 'bits': bits(-B, B), 'headroom_32': 32 - bits(-B, B),
         'product_bound': pmax, 'product_bits': bits(-pmax, pmax)}
    if name in MULT:
        pb = B * MULT[name]; r['rq_prod_bound'] = pb; r['rq_prod_bits'] = bits(-pb, pb); r['headroom_55'] = 55 - bits(-pb, pb)
    rows.append(r)
L = ['%-6s %5s %6s %7s %9s %9s %12s %6s %5s %8s %11s %5s %14s %5s %8s' % ('layer', 'A_max', 'inputs', 'outputs', 'max|w|', 'max|bias|',
     'bound', 'at', 'bits', 'hr(32)', 'max|w|*A', 'bits', 'rq_prod bound', 'bits', 'hr(55)')]
for r in rows:
    L.append('%-6s %5d %6d %7d %9d %9d %12d %6d %5d %8d %11d %5d %14s %5s %8s' % (r['layer'], r['A_max'], r['inputs'], r['outputs'],
             r['max_abs_w'], r['max_abs_bias'], r['bound'], r['at_output'], r['bits'], r['headroom_32'], r['product_bound'],
             r['product_bits'], r.get('rq_prod_bound', 'n/a'), r.get('rq_prod_bits', 'n/a'), r.get('headroom_55', 'n/a')))
L.append('int8 x int8 worst product: -128 x -128 = 16384, bits %d' % bits(-16384, 16384))
txt = '\n'.join(L); print(txt); open(outp, 'w').write(txt + '\n')
