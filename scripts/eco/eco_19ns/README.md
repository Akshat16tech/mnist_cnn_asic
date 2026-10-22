# Post-route ECO inputs and tools (19 ns signoff database p63_19ns_eco)

The evidence calls this ECO strike 2b; it is the third attempt. insert.tcl and
../post_route_insert.tcl are kept byte for byte as the p63 run executed them, comments
included, so their sha256 values below still match.

- insert.tcl, list.tsv, swaps.txt: byte copies of docs/evidence/eco_19ns_2026-10-08 (the files the p63 run read).
  swaps.txt holds the 217 driver swaps to buf_12; list.tsv the 93 SRAM address pins and the clk1 pin that get a buffer
  next to the pin; insert.tcl inserts those buffers and splits net2620.
- ../post_route_insert.tcl: the Tcl the p63 run executed (sha256 starts 5fe4e179b732ad23): antenna_post_route.tcl plus
  one line that sources ECO_INSERT before the full detailed route.
- ../post_route_insert.sh: the run copy with its absolute Tcl path replaced by the repo path (the only change).
- ../summary_19ns.py: the summary block of the chain that produced p63 (summary_p63_19.txt in the evidence).
- ../../sta/body_19ns.tcl: the STA body the 9-corner estimate-library runs sourced.
- ../../reproduce_19ns.sh: runs all of it from a fresh clone and compares the result with the p63 evidence.
