import sys, os, numpy as np
hexf, C, N = sys.argv[1], sys.argv[2], int(sys.argv[3])
sys.path.insert(0, '.'); sys.path.insert(0, 'model')
from common.mnist_input import quantize_pixel, load_mnist
import full_golden_model as golden
lines = open(hexf).read().split('\n')
toks = [(i, s.strip()) for i, s in enumerate(lines) if s.strip()]
assert len(toks) == 14344, len(toks)
b = np.array([int(s, 16) for _, s in toks]); b = np.where(b > 127, b - 256, b)
p = golden.load_params()
print('param keys:', ' '.join(sorted(p)))
W2, B2 = p['fc2_w'].reshape(10, 32), p['fc2_b']
cat = np.concatenate([p[k].reshape(-1) for k in ('conv1_w', 'conv2_w', 'fc1_w', 'fc2_w')])
print('hex == conv1|conv2|fc1|fc2 (C order):', bool(np.array_equal(cat, b)))
tail = b[-320:]
if np.array_equal(tail, W2.reshape(-1)): order = 'C'
elif np.array_equal(tail, W2.T.reshape(-1)): order = 'T'
else: sys.exit('fc2 region of the hex matches neither fc2_w nor its transpose')
print('fc2 region: last 320 entries, order', order)
imgs, labels = load_mnist(N)
F, D0 = [], []
for k in range(N):
    sp = [q - 256 if q > 127 else q for q in (quantize_pixel(int(x)) for x in imgs[k])]
    d, inter = golden.predict(np.array(sp, dtype=np.int64), p)
    f1 = np.asarray(inter['fc1']).reshape(-1).astype(np.int64)
    assert np.array_equal(W2 @ f1 + B2, np.asarray(inter['fc2']).reshape(-1)), 'fc2 recompute differs'
    F.append(f1); D0.append(d)
print('clean golden digits:', D0, 'labels:', [int(x) for x in labels[:N]])
best = None
for c in range(10):
    for j in range(32):
        o = int(W2[c, j])
        for v in range(-128, 128):
            if v == o: continue
            W = W2.copy(); W[c, j] = v
            dd = [int(np.argmax(W @ F[k] + B2)) for k in range(N)]
            flips = [k for k in range(N) if dd[k] != D0[k]]
            if not flips: continue
            key = (len(flips) != 1, abs(v - o))
            if best is None or key < best[0]:
                best = (key, c, j, o, v, [(k, dd[k]) for k in flips])
assert best, 'no fc2 byte flips any of the images'
(_, dl), c, j, o, v, fl = best
pos = 14344 - 320 + (c * 32 + j if order == 'C' else j * 10 + c)
li, s = toks[pos]
nv = '%02x' % (v & 0xff); nv = nv.upper() if s.isupper() else nv
assert len(s) == 2
lines[li] = lines[li].replace(s, nv)
open(os.path.join(C, 'weights_all_canary.hex'), 'w').write('\n'.join(lines))
exp = [(k, int(labels[k]), D0[k], nd) for k, nd in fl]
open(os.path.join(C, 'expected.txt'), 'w').write(repr(exp) + '\n')
print('fault: fc2_w[%d][%d] %d -> %d (delta %d), hex line %d %s -> %s' % (c, j, o, v, dl, li + 1, s, nv))
print('expected: %d of %d images flip: %s; the others still agree' % (len(fl), N, ', '.join('image %d golden %d -> RTL %d' % (k, D0[k], nd) for k, nd in fl)))
print('expected assert list:', repr(exp))
