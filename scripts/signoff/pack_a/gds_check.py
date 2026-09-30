# KLayout batch script: klayout -b -r gds_check.py -rd gds=<file> -rd out=<file>
import pya
ly = pya.Layout()
ly.read(gds)
tops = [c.name for c in ly.top_cells()]
bb = ly.top_cells()[0].dbbox() if tops else None
layers = sorted((ly.get_info(i).layer, ly.get_info(i).datatype) for i in ly.layer_indexes())
empty = [c.name for c in ly.each_cell() if c.is_empty()]
with open(out, "w") as f:
    f.write("tops %d %s\n" % (len(tops), " ".join(tops)))
    f.write("dbu %.6f\n" % ly.dbu)
    f.write("bbox %.3f %.3f %.3f %.3f\n" % (bb.left, bb.bottom, bb.right, bb.top) if bb else "bbox none\n")
    f.write("cells %d\n" % ly.cells())
    f.write("empty_cells %d %s\n" % (len(empty), " ".join(empty[:20])))
    f.write("layers %d %s\n" % (len(layers), " ".join("%d/%d" % l for l in layers)))
