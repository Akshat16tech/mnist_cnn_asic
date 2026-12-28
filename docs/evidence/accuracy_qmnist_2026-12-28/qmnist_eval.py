"""INT8 golden model, model/full_golden_model.py predict(), on MNIST test, QMNIST test 0 to 9,999 and QMNIST test 10,000 to 59,999.
Usage: python3 qmnist_eval.py REPO WORKDIR MNIST_DIR"""
import gzip, hashlib, os, sys
for k in ('OMP_NUM_THREADS', 'OPENBLAS_NUM_THREADS', 'MKL_NUM_THREADS'): os.environ[k] = '1'
import multiprocessing as mp
import numpy as np
R, W, M = sys.argv[1:4]
sys.path[:0] = [R, R + '/model']
import full_golden_model as g
from common.mnist_input import quantize_pixel, self_test
rd = lambda p: (gzip.open if p.endswith('.gz') else open)(p, 'rb').read()
sha = lambda p: hashlib.sha256(rd(p)).hexdigest()
Q = np.array([(quantize_pixel(b) + 128) % 256 - 128 for b in range(256)], dtype=np.int64)
P = g.load_params(R)
qi = np.frombuffer(rd(W + '/qmnist-test-images-idx3-ubyte.gz')[16:], np.uint8).reshape(-1, 784)
ql = np.frombuffer(rd(W + '/qmnist-test-labels-idx2-int.gz')[12:], '>i4').reshape(-1, 8)
mi = np.frombuffer(rd(M + '/t10k-images-idx3-ubyte')[16:], np.uint8).reshape(-1, 784)
ml = np.frombuffer(rd(M + '/t10k-labels-idx1-ubyte')[8:], np.uint8).astype(int)
X = np.concatenate([mi, qi]); C = 500
def chunk(k):
    f = '%s/%s/%03d.npy' % (W, KEY, k)
    if not os.path.exists(f):
        o = []
        for n in range(k * C, (k + 1) * C):
            p = Q[X[n]]; g.assert_quantized_domain(p, 'image', n); o.append(g.predict(p, P)[0])
        np.save(f + '.part.npy', np.array(o)); os.replace(f + '.part.npy', f)
    return k
src = [R + '/model/full_golden_model.py', R + '/common/mnist_input.py'] + sorted(R + '/weights/' + x for x in ['%s_weights_int8.npy' % l for l in ('conv1', 'conv2', 'fc1', 'fc2')] + ['hex/%s_bias.hex' % l for l in ('conv1', 'conv2', 'fc1', 'fc2')])
KEY = 'pred_' + hashlib.sha256(''.join(map(sha, src)).encode()).hexdigest()[:12]
def bat():
    try: return int(open('/sys/class/power_supply/BAT1/capacity').read())
    except OSError: return 100
def line(name, ok):
    n, k = len(ok), int(ok.sum()); p = k / n; z = 1.96; d = 1 + z * z / n; c = (p + z * z / 2 / n) / d; h = z * (p * (1 - p) / n + z * z / 4 / n / n) ** .5 / d
    return '%s: %d / %d correct, %.3f %%, 95 %% interval %.3f to %.3f %%' % (name, k, n, 100 * p, 100 * (c - h), 100 * (c + h))
if __name__ == '__main__':
    assert X.shape == (70000, 784) and ql.shape == (60000, 8) and not self_test()
    same = int((ql[:10000, 0] == ml).sum()); print('labels: %d of 10000 QMNIST entries 0 to 9999 equal the MNIST test labels' % same)
    if same != 10000: sys.exit('STOP: the labels differ')
    os.makedirs(W + '/' + KEY, exist_ok=True); N = len(X) // C
    with mp.Pool(max(1, min(4, os.cpu_count() - 1))) as pool:
        for i, k in enumerate(pool.imap_unordered(chunk, range(N)), 1):
            if i % 10 == 0: print('%d of %d images' % (i * C, N * C), flush=True)
            if bat() <= 25: pool.terminate(); sys.exit('SLEEP NOW: the battery is at 25 % or below; paste again to resume')
    y = np.concatenate([np.load('%s/%s/%03d.npy' % (W, KEY, k)) for k in range(N)]); a, b, c = y[:10000], y[10000:20000], y[20000:]; t = ql[10000:, 0]
    old = np.isin(ql[10000:, 2], ql[:10000, 2]); d = np.abs(mi.astype(int) - qi[:10000].astype(int)).max(1); ok = c == t
    out = [sha(p) + '  ' + p[len(R) + 1:] for p in src] + [line('control, MNIST test (record: 9,903)', a == ml), line('control, QMNIST 0 to 9,999', b == ml),
        'MNIST against QMNIST 0 to 9,999: %d digits differ in the prediction; largest pixel difference: median %d, max %d of 255' % ((a != b).sum(), np.median(d), d.max()),
        line('RESULT, QMNIST 10,000 to 59,999', ok), line('  writers also in entries 0 to 9,999 (%d)' % len(set(ql[10000:, 2][old])), ok[old]), line('  other writers (%d)' % len(set(ql[10000:, 2][~old])), ok[~old]),
        '  wrong by digit 0 to 9: ' + ' '.join(str(int(((t == n) & ~ok).sum())) for n in range(10)), 'must fail, labels shifted by one entry: %d / 50000 correct' % (c == np.roll(t, 1)).sum()]
    print('\n'.join(out)); open(W + '/result.txt', 'w').write('\n'.join(out) + '\n')
    np.savetxt(W + '/predictions.csv', np.column_stack([np.arange(60000), ql[:, 0], y[10000:]]), '%d', ',', header='entry,label,prediction', comments='')
    print('CONTROL ' + ('PASS' if (a == ml).sum() == 9903 else 'FAIL, do not use the result'))
