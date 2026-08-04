import struct, sys
def strnames(path):
    names=[]
    with open(path,'rb') as f:
        while True:
            hdr=f.read(4)
            if len(hdr)<4: break
            ln,rt,dt=struct.unpack('>HBB',hdr)
            if ln<4: break
            data=f.read(ln-4)
            if rt==0x06:  # STRNAME
                names.append(data.rstrip(b'\x00').decode('ascii','replace'))
    return names
n=strnames(sys.argv[1])
for x in n: print(x)
