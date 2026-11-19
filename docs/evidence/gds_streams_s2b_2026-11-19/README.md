# KLayout and Magic GDS streams of s2b

census.rb (KLayout batch run by census.sh) reads one GDS and counts cells, instances (each array member counted) and shapes per layer summed over cells, without flattening. compare.txt (cmp412.py) puts the two streams side by side. inputs.sha256 has the KLayout stream 4c77f84198b8a4e7 (51,407,926 bytes) and the Magic stream 1fcb24d6a591cd39 (106,860,068 bytes, the same bytes as final/gds, the GDS of record). The two reads took 6 s and 5 s and peaked at 600,080 and 601,012 kB.

Every layer used inside the cells has the same shape count in both streams, including the SRAM layers 22/21, 22/22, 33/42, 33/43, 81/2 and 81/4 and areaid.diode 81/23. Both streams carry the bitcell geometry.

The differences are these. Layer 81/14 has 1 shape in the Magic stream and none in the KLayout stream, and the flow's XOR ignores 81/14 and 235/4 (KLAYOUT_XOR_IGNORE_LAYERS in resolved.json), so that shape is never compared. The Magic stream has 1,043,694 more shapes on li1 to met5 and their vias (via 68/44 has 236,253 against 75) and 239,377 fewer instances (198,379 against 437,756). The KLayout stream keeps 173 VIA_ cells that the Magic stream does not have, so Magic writes the routing vias as shapes where KLayout places them as cells. That fits the 55,452,142 byte size difference; the bytes were not split by layer. The Magic stream names its 156 SRAM library cells with a UZ_ prefix. met5 (72/20) has 236 shapes in the KLayout stream and 118 in the Magic stream, and that was not looked into.

Tools: KLayout 0.29.8, open_pdks 0fe599b2.
