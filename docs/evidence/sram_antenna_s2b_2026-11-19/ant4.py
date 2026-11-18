import odb
db = odb.dbDatabase.create()
odb.read_db(db, "/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb")
for mn, pn in (("sky130_fd_sc_hd__inv_2", "A"), ("sky130_sram_1kbyte_1rw1r_8x1024_8", "addr0[0]"), ("sky130_sram_1kbyte_1rw1r_8x1024_8", "clk0"), ("sky130_sram_1kbyte_1rw1r_8x1024_8", "din0[0]")):
    mt = db.findMaster(mn).findMTerm(pn)
    h = mt.hasDefaultAntennaModel()
    g = "-"
    if h:
        try:
            g = [(round(a, 4), (l.getName() if l else 'nolayer')) for a, l in mt.getDefaultAntennaModel().getGateArea()]
        except Exception as e:
            g = "error %s" % e
    try:
        d = [(round(a, 4), (l.getName() if l else 'nolayer')) for a, l in mt.getDiffArea()]
    except Exception as e:
        d = "error %s" % e
    print("PY %s/%s has_model %s gate %s diff %s" % (mn, pn, h, g, d))
print("STAGE done")
