import pya
ly = pya.Layout(); ly.read(gds); top = ly.top_cells()[0]
li = ly.find_layer(235, 4)
if li is None:
    print("   235/4 not present")
else:
    print("   235/4 top shapes:", [str(s.dbbox()) for s in top.shapes(li).each()][:5], "hierarchy bbox:", top.dbbox(li))
