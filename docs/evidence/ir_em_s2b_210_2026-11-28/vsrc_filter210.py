# Keeps the sources of the 224-source edge model whose x lies within 100 um of the left or right die edge
# (die x 0 to 2084.08 um), the edge rule of check_ir.py. Usage: python3 vsrc_filter210.py IN_DIR OUT_DIR
import sys
src, dst = sys.argv[1:3]
for net, want in (('VDD', 106), ('VSS', 104)):
    keep = [l for l in open('%s/vsrc_edge_%s.loc' % (src, net)) if l.strip() and min(float(l.split(',')[0]), 2084.08 - float(l.split(',')[0])) <= 100]
    assert len(keep) == want, (net, len(keep))
    open('%s/vsrc_edge_%s.loc' % (dst, net), 'w').write(''.join(keep))
    print(net, 'sources kept', len(keep))
