import pya
G = "/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/gds/mnist_cnn_top.gds"
N = {(64,20):"nwell",(65,20):"diff",(65,44):"tap",(66,20):"poly",(66,44):"licon",(67,20):"li1",(67,44):"mcon",(68,20):"met1",(68,44):"via",(69,20):"met2",(69,44):"via2",(70,20):"met3",(70,44):"via3",(71,20):"met4",(71,44):"via4",(72,20):"met5",(93,44):"nsdm",(94,20):"psdm",(235,4):"prBoundary"}
ly = pya.Layout(); ly.read(G); top = ly.top_cell()
print("top", top.name, "layers", len(list(ly.layer_indexes())))
for li in sorted(ly.layer_indexes(), key=lambda i: (ly.get_info(i).layer, ly.get_info(i).datatype)):
    f = ly.get_info(li); n = 0; it = top.begin_shapes_rec(li)
    while not it.at_end():
        n += 1; it.next()
    print(f"{f.layer}/{f.datatype}", N.get((f.layer, f.datatype), ""), n)
