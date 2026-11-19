# Single-swap ECO on a copy of the s2b layout

The work copy is in.odb (sha256 ed0ce8b332ab6f4a), the same file as in eco_method_s2b_2026-11-18. The layout of record is not changed.

The ECO makes one swap, fanout2936 from buf_4 to buf_12. It is the best single swap that fits the filler space in analysis/whatif.log of eco_method_s2b_2026-11-18. Before routing it moves the target path at ss_n40C from -1.0869 to -0.8110 and worst setup to -0.8458, and needs 4600 DBU more width. The ECO is eco_local3.tcl from that folder with SWAPS set to this one pair (single.sh). The re-sign is the same as for eco_a22o and eco_sized (resign1.sh is resign.sh with the HEAD check moved to 33b7ea0 and /usr/bin/time -v on each capped call).

The cell fanout2936 stays at x 922760. Two fillers are removed and the span 922760 to 930580 (7820 DBU) is refilled; no cell moved. Detailed route violations went 52, 6, 8, 0 and drt.drc is empty.

The DEF diff against the s2b final DEF (defdiff_full.txt, touched.txt) shows 1 component changed, 2 only in the record DEF, 1 only in the ECO DEF, 2 nets only in the ECO DEF, 7 nets changed. Two of the 7 are on fanout2936 (net2936, net2937). Five are not: _10976_, _13306_, _14290_, net1060 and net2700. eco_sized rerouted the same five plus net2953, so five of its six changes on untouched nets also appear with this swap alone.

In sta/compare.txt, max_ss_100C_1v60 setup goes from 0.7534 to 0.9664 and ss_n40C from -1.0869 to -0.8455. The other 8 corners and every hold value are unchanged. LVS matches (lvs.netgen.rpt.gz) and cec is UNSAT with the canary SAT (cec.log).

The gain is smaller than eco_sized with its three swaps (ss_n40C -0.7532, max_ss 1.1251), and eco_a22o made both worse. It fails the local ECO check because the router changed five nets that touch no resized cell. It is not adopted.

Peak resident memory per call, from rss.txt, is ECO 3537860 kB, RCX 404988 to 407216 kB, STA 450376 to 458380 kB, Magic 1347084 kB. The prlimit caps (7 GB, 6 GB for Magic) limit address space, which is larger than resident memory, so these numbers do not show that a 4 GB cap would pass.

eco.odb 458af33e2bc36d80, eco.def e3822ca69aa8cddd, eco.nl.v dd25ada6d581e0e2 (inputs.sha256; not committed).

Tools: OpenROAD ad808fd83c07, Magic 8.3.489, open_pdks 0fe599b2.
