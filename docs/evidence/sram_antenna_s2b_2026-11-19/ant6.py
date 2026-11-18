import odb
db = odb.dbDatabase.create()
odb.read_db(db, "/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb")
b = db.getChip().getBlock()
n = nd = 0; ex = []
for net in b.getNets():
    if net.getSigType() in ("POWER", "GROUND"): continue
    ins = [it for it in net.getITerms() if it.isInputSignal()]
    dio = [it for it in ins if "__diode" in it.getInst().getMaster().getName()]
    gates = [it for it in ins if it not in dio]
    if gates and all(it.getInst().getMaster().getName().startswith("sky130_sram") for it in gates):
        n += 1
        if dio: nd += 1
        if len(ex) < 2: ex.append((net.getName(), [it.getInst().getName() + "/" + it.getMTerm().getName() for it in gates][:2], len(dio)))
print("SRAM-only nets", n, "of which with a diode", nd)
print("examples", ex)
print("STAGE done")
