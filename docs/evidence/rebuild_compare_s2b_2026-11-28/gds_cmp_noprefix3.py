import sys, struct, re, collections
PRE = re.compile(rb'^[A-Z0-9]{2}_(?=sky130_)')
def recs(p):
    with open(p, 'rb') as f:
        while True:
            hd = f.read(4)
            if len(hd) < 4:
                return
            ln, rt, dt = struct.unpack('>HBB', hd)
            body = f.read(ln - 4) if ln >= 4 else b''
            if rt in (0x01, 0x05) and len(body) == 24:
                body = b'\0' * 24
            if rt in (0x06, 0x12):
                body = PRE.sub(b'', body)
            yield rt, dt, body
            if rt == 0x04:
                return
def recs_raw(p):
    with open(p, 'rb') as f:
        while True:
            hd = f.read(4)
            if len(hd) < 4:
                return
            ln, rt, dt = struct.unpack('>HBB', hd)
            body = f.read(ln - 4) if ln >= 4 else b''
            if rt in (0x01, 0x05) and len(body) == 24:
                body = b'\0' * 24
            yield rt, dt, body
            if rt == 0x04:
                return
a, b = sys.argv[1], sys.argv[2]
i = 0
d = collections.Counter()
pa = collections.Counter()
for ra, rb in zip(recs(a), recs(b)):
    i += 1
    if ra != rb:
        d[ra[0]] += 1
        if sum(d.values()) <= 5:
            print('  record', i, 'type', hex(ra[0]), ra[2][:60], rb[2][:60])
print('records compared', i, 'differing after date and prefix strip', sum(d.values()), dict(d))
for p in (a, b):
    c = collections.Counter()
    for rt, dt, body in recs_raw(p):
        if rt == 0x06:
            m = re.match(rb"^([A-Z]{2})_sky130_", body)
            if m:
                c[m.group(1).decode()] += 1
    print('sram cell prefixes', dict(c), p.split('/runs/')[1])
