import sys, struct, collections
NAMES = {0x00: 'HEADER', 0x01: 'BGNLIB', 0x02: 'LIBNAME', 0x03: 'UNITS', 0x04: 'ENDLIB',
         0x05: 'BGNSTR', 0x06: 'STRNAME', 0x07: 'ENDSTR', 0x08: 'BOUNDARY', 0x09: 'PATH',
         0x0A: 'SREF', 0x0B: 'AREF', 0x0C: 'TEXT', 0x0D: 'LAYER', 0x0E: 'DATATYPE',
         0x0F: 'WIDTH', 0x10: 'XY', 0x11: 'ENDEL', 0x12: 'SNAME', 0x13: 'COLROW',
         0x16: 'TEXTTYPE', 0x17: 'PRESENTATION', 0x19: 'STRING', 0x1A: 'STRANS',
         0x1B: 'MAG', 0x1C: 'ANGLE', 0x2B: 'PROPATTR', 0x2C: 'PROPVALUE', 0x30: 'BOX'}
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
            yield rt, dt, body
            if rt == 0x04:
                return
def show(rt, dt, body):
    nm = NAMES.get(rt, hex(rt))
    if dt == 6:
        return nm + ' ' + body.rstrip(b'\0').decode('ascii', 'replace')[:80]
    if dt == 3 and body:
        v = struct.unpack('>%di' % (len(body) // 4), body)
        return nm + ' ' + str(v[:6]) + (' ...(%d)' % len(v) if len(v) > 6 else '')
    if dt == 2 and body:
        v = struct.unpack('>%dh' % (len(body) // 2), body)
        return nm + ' ' + str(v[:6])
    return nm + ' len %d' % len(body)
a, b = sys.argv[1], sys.argv[2]
ca, cb = collections.Counter(), collections.Counter()
diff = 0
shown = 0
cur = ''
i = 0
for ra, rb in zip(recs(a), recs(b)):
    i += 1
    if ra[0] == 0x06:
        cur = show(*ra)
    ca[ra[0]] += 1
    cb[rb[0]] += 1
    if ra != rb:
        diff += 1
        if shown < 10:
            print('record %d in %s' % (i, cur))
            print('   A: ' + show(*ra))
            print('   B: ' + show(*rb))
            shown += 1
print('records compared', i, 'differing', diff)
for k in sorted(set(ca) | set(cb)):
    if ca[k] != cb[k]:
        print('count differs', NAMES.get(k, hex(k)), ca[k], cb[k])
