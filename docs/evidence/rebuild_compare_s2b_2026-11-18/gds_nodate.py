import sys, hashlib, struct
def h(p):
    s = hashlib.sha256()
    n = 0
    with open(p, 'rb') as f:
        while True:
            hd = f.read(4)
            if len(hd) < 4:
                break
            ln, rt = struct.unpack('>HB', hd[:3])
            body = f.read(ln - 4) if ln >= 4 else b''
            if rt in (0x01, 0x05) and len(body) == 24:
                body = b'\0' * 24
                n += 1
            s.update(hd)
            s.update(body)
            if rt == 0x04:
                break
    return s.hexdigest()[:16], n
for p in sys.argv[1:]:
    d, n = h(p)
    print(d, 'date records zeroed', n, p)
