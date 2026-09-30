Metal density on the signoff GDS of so_ef854d9_eco2 (2026-09-30)

Input: final/klayout_gds/mnist_cnn_top.klayout.gds, the GDS deliverable, sha256 4fee39b8537e47f606bc2fbc560672629b46d2f3256b44ac1550be7f1662f375.
Deck: libs.tech/klayout/drc/met_min_ca_density.lydrc from sky130A (open_pdks 0fe599b2), sha256 4e4a63809f597bdf9bbf69901fe0df1e8edaf67ad39d659637db7c953e0289b6, copied here unchanged.
Command: run_density.sh, which calls klayout -b -r met_min_ca_density.lydrc -rd input=<gds> -rd top_cell=mnist_cnn_top -rd report=density.lyrdb. KLayout 0.29.8. rc=0 elapsed_s=58; watch.sh guarded swap and disk and logged a clean end (watch.log.txt).

What the deck checks: for li1 and met1 to met5 it computes clear area = 1 - (drawing plus fill area) / chip area, with the chip area taken from the 235/4 boundary (0 to 2200 um in this GDS). A layer fails when its clear area is below 0.40 (below 0.24 for met5), so this is a maximum metal density rule: at most 60 % metal (76 % for met5). Every datatype of each layer counts except 5, 10 and 44 (44 is the via cut layer).

Result: 0 report items; 6 of 6 layers logged and passing.
   li1  clear area 0.7335  metal 0.2665  rule: clear >= 0.40, so metal <= 0.60   PASS
   m1   clear area 0.8326  metal 0.1674  rule: clear >= 0.40, so metal <= 0.60   PASS
   m2   clear area 0.9006  metal 0.0994  rule: clear >= 0.40, so metal <= 0.60   PASS
   m3   clear area 0.9677  metal 0.0323  rule: clear >= 0.40, so metal <= 0.60   PASS
   m4   clear area 0.9173  metal 0.0827  rule: clear >= 0.40, so metal <= 0.60   PASS
   m5   clear area 0.8594  metal 0.1406  rule: clear >= 0.24, so metal <= 0.76   PASS

Limits:
- The only other density rules in the PDK KLayout decks are vpp.5a to vpp.5c in sky130A.lydrc, which apply only inside vpp capacitor structures. sky130A_mr.drc, the signoff DRC deck, has no density rule. No minimum metal density rule is checked by any KLayout deck here.
- Magic's DRC deck was not examined for density rules.
- The Magic GDS is not used: its 235/4 boundary is twice the die size, which would inflate the clear area.

Files: README.txt, density_table.txt, density.lyrdb, density.log.txt, met_min_ca_density.lydrc, run_density.sh, watch.sh, watch.log.txt.
