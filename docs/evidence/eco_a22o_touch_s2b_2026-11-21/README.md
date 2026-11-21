# Touch check of eco_a22o on a copy of s2b

eco_a22o is one of the two local ECOs of eco_method_s2b_2026-11-18: _19295_ from a22o_1 to a22o_2 and a new buf_2, eco_buf1, that drives _19355_/A2. That folder checked eco_sized for nets changed without a pin on a resized cell. This folder runs the same check on eco_a22o.

defdiff.txt compares the s2b DEF (A) with the eco_a22o DEF (B). Components go from 176,836 to 176,837: two fillers removed, ECO_FILL_1, ECO_FILL_2 and eco_buf1 added, _19295_ changed. Nets go from 24,075 to 24,078; VDD, VSS and eco_buf1_n are only in B. 6 nets changed.

touched.txt is touched.py (sha16 3a1a71e55f1ae0df) on the eco_a22o DEF with the cells _19295_ and eco_buf1 and the 6 changed nets. Every changed net has a pin on one of the two cells: _03270_, _03272_, _03273_, _03280_ and net161 on _19295_, _03332_ on eco_buf1/A. No net without such a pin changed.

route_delta.txt: the 7 ECO nets, eco_buf1_n included, go from 275.34 to 284.56 um of wire, with 65 vias before and after. route_delta2.txt adds the design total, 1,260,074.805 to 1,260,084.025 um.

eco_sized changed 6 nets with no pin on a resized cell (_10976_, _13306_, _14290_, net1060, net2700, net2953). eco_a22o changed none. Neither ECO is on the layout of record.
