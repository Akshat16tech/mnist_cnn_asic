"""Checks on the QMNIST run: accuracy by NIST series, overlap with the training set and with entries 0 to 9,999, pixel differences from MNIST.
Usage: python3 qmnist_checks.py PREDICTIONS_CSV QMNIST_DIR MNIST_IMAGES"""
import gzip, sys
import numpy as np
csv, q, m = sys.argv[1:4]
lab = lambda f: np.frombuffer(gzip.open(q + '/' + f).read()[12:], '>i4').reshape(-1, 8)
t, l = lab('qmnist-train-labels-idx2-int.gz'), lab('qmnist-test-labels-idx2-int.gz')
e, y, p = np.loadtxt(csv, delimiter=',', skiprows=1, dtype=int).T
assert (e == np.arange(60000)).all() and (y == l[:, 0]).all() and t.shape == (60000, 8)
for name, s in (('entries 0 to 9,999', e < 10000), ('entries 10,000 to 59,999', e >= 10000)):
    for h in (0, 1, 4):
        k = s & (l[:, 1] == h); n = int(k.sum()); c = int((p == y)[k].sum())
        print('%s, series %d: ' % (name, h) + ('%d / %d correct, %.2f %%' % (c, n, 100 * c / n) if n else 'no images'))
a, b = l[:10000], l[10000:]
for name, c, what in (('NIST digit index', 5, 'digits'), ('NIST writer', 2, 'writers')):
    B = set(b[:, c].tolist())
    print('%s: %d %s in entries 10,000 to 59,999, %d of them in the QMNIST training set, %d in entries 0 to 9,999' % (name, len(B), what, len(B & set(t[:, c].tolist())), len(B & set(a[:, c].tolist()))))
x = np.frombuffer(open(m, 'rb').read()[16:], np.uint8).reshape(-1, 784).astype(int)
z = np.frombuffer(gzip.open(q + '/qmnist-test-images-idx3-ubyte.gz').read(16 + 7840000)[16:], np.uint8).reshape(-1, 784).astype(int)
d = np.abs(x - z).max(1)
print('entries 0 to 9,999 against the MNIST images: %d with a pixel difference above 3, %d above 100' % ((d > 3).sum(), (d > 100).sum()))
print('entries above 100: ' + ' '.join(map(str, np.where(d > 100)[0])))
