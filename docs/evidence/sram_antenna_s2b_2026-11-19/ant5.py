import odb
from collections import Counter
db = odb.dbDatabase.create()
odb.read_db(db, "/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb")
m = db.findMaster("sky130_sram_1kbyte_1rw1r_8x1024_8")
c = Counter()
for mt in m.getMTerms():
    io = mt.getIoType(); st = mt.getSigType()
    if st in ("POWER", "GROUND"): continue
    g = [round(a, 4) for a, l in mt.getDefaultAntennaModel().getGateArea()] if mt.hasDefaultAntennaModel() else []
    c[(io, tuple(g))] += 1
for k, v in sorted(c.items(), key=str): print("PIN", k[0], "gate", list(k[1]), "count", v)
print("SRAM instances", sum(1 for i in db.getChip().getBlock().getInsts() if i.getMaster().getName() == m.getName()))
print("STAGE done")
