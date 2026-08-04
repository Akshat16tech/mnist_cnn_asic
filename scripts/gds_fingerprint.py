import struct, sys, hashlib

RT = {0x00:'HEADER',0x01:'BGNLIB',0x02:'LIBNAME',0x03:'UNITS',
      0x04:'ENDLIB',0x05:'BGNSTR',0x06:'STRNAME',0x07:'ENDSTR'}

def fingerprint(path):
    libname=None; ver=None; mod=None; units=None
    nstr=0; names=[]
    ch=hashlib.sha256()          # content hash, timestamps excluded
    with open(path,'rb') as f:
        while True:
            hdr=f.read(4)
            if len(hdr)<4: break
            ln,rt,dt=struct.unpack('>HBB',hdr)
            if ln<4: break
            data=f.read(ln-4)
            if rt==0x00 and len(data)>=2:
                ver=struct.unpack('>h',data[:2])[0]
            elif rt==0x01:
                v=struct.unpack('>12h',data[:24])
                mod="%04d-%02d-%02d %02d:%02d:%02d"%v[0:6]
            elif rt==0x02:
                libname=data.rstrip(b'\x00').decode('ascii','replace')
            elif rt==0x03 and len(data)>=16:
                units=struct.unpack('>8B',data[:8]),  # raw, just for compare
                units=data[:16].hex()
            elif rt==0x05:
                nstr+=1
            elif rt==0x06:
                n=data.rstrip(b'\x00').decode('ascii','replace')
                if len(names)<5: names.append(n)
            # exclude BGNLIB/BGNSTR (timestamp-bearing) from content hash
            if rt not in (0x01,0x05):
                ch.update(bytes([rt,dt])); ch.update(data)
    return dict(ver=ver,lib=libname,mod=mod,units=units,nstr=nstr,
                names=names,content=ch.hexdigest())

for p in sys.argv[1:]:
    try: r=fingerprint(p)
    except Exception as e:
        print(f"{p}: PARSE ERROR {e}"); continue
    print(f"--- {p}")
    print(f"    gds_ver   : {r['ver']}")
    print(f"    libname   : {r['lib']}")
    print(f"    written   : {r['mod']}")
    print(f"    units     : {r['units']}")
    print(f"    structures: {r['nstr']}")
    print(f"    first cells: {r['names']}")
    print(f"    CONTENT-SHA(no timestamps): {r['content']}")
