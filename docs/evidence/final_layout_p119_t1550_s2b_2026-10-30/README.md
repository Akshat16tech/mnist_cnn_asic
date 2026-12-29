# Layout of record: p119_final_t1550_s2b at 15.5 ns

This folder is the entry point for the s2b layout. The full flow run is
pnr/openlane/runs/p119_final_t1550 (config pnr/openlane/config_final_t1550.json); the
layout of record is the resume run pnr/openlane/runs/p119_final_t1550_s2b, after a
post-route ECO on the step-43 database of the flow run.

## Route history

Every ECO starts again from the same step-43 database and repeats the lists of the
passes before it, then adds its own. Each one ends with antenna repair and an
incremental detailed route. Counts are from the eco.log of each ECO folder.

| Step | Adds | Route DRC | Antenna, diodes | Result |
|---|---|---|---|---|
| pass 1 | buffers on 16 SRAM pins and 2 nets over the 0.75 ns slew limit | 0 | 0, 639 | superseded by pass 2 |
| pass 2 | the pass-1 list plus 3 SRAM clock pins, 20 buffers in all | 0 | 0, 619 | 15 non-address pins still over 0.75 ns |
| pass 3 | every non-address pin over 0.60 ns in the flow run | 0 | 0, 609 | 1 pin over 0.75 ns after the reroute |
| pass 4 | all 64 feature-SRAM din0 pins and the pass-3 leftovers, 73 buffers and 22 driver swaps | 0 | 0, 605 | ant4: 201 of 220 address pins over 0.077 ns at max_ss |
| strike 1 (s1) | 193 upsizes to buf_12 on the address drivers (scripts/eco/p119_t1550/swaps.txt) | 0 | 0, 614 | 121 address pins left on the next list (list_2b.tsv) |
| strike 2b (s2b) | 121 address buffers from list_2b.tsv, one net split (driver fanout 10) | 0 | 0, 615 | 0 of 220 address pins over 0.077 ns, worst 0.0689 ns |

Corrected 29 Dec 2026: pass 4 read 95 buffers. It is 95 edits, 73 buffers and 22 driver swaps.

Passes 2 to 4 and the ant4 result are recorded in final_layout_p119_t1550_2026-10-29.
The address slew result is in sram_breakeven_waivers_s2b_2026-11-17 (W-SLEW in WAIVERS.md).

## Hash chain

From the ECO input to the GDS, full sha256 in eco_chain_s2b_2026-11-17/chain.tsv:
step-43 odb 766918bb6af7921f, ECO output 57594d684d7097bd (also the resume input),
final netlist 23871c2910780f15, GDS 1fcb24d6a591cd39. The synthesis netlist is
a0bf2e0802fbd65d. The message of tag signoff-15p5ns-s2b records the same hashes.

## Result

Setup +0.7534 ns at max_ss and hold +0.0643 ns at max_ff, TNS 0 at the 9 corners
(sta_est_9corner_s2b_2026-10-30). Route DRC, KLayout DRC, LVS and antenna 0, with 615
diodes; 47,448 standard cells and 11 SRAMs (eco_chain_s2b_2026-11-17).

## SRAM ports

All 11 SRAMs are sky130_sram_1kbyte_1rw1r_8x1024_8. Port 0, the read-write port, is
used only for writes, so its 8 read data bits on each macro, 88 in all, are on nets
with no load (erc_netlist_s2b_2026-11-19). Port 1 does every read; each buffer
registers its read data, so address to data is two cycles (ARCHITECTURE.md).

## Scans

Two scans of pnr/openlane/runs/p119_final_t1550_s2b. MANIFEST.sha256 covers both
files and this README.

scans/digest_s2b.txt is a digest of 218 log and report files, 3,687,477 lines. With the 15 benign patterns of the allow list hidden, one pattern is left: 1,584 STA report lines with VIOLATED slack, all in step 11-openroad-stapostpnr. It finds 0 errors and 0 warnings, and LVS "circuits match uniquely" twice.

scans/vbreak_s2b.txt splits those lines by step folder and lists the violators in the checks.rpt of step 11 for each corner. Every violator is max slew on SRAM address pins against the 0.040 ns limit of the SRAM liberty: 220 at each of the three SS corners, 60 at max_tt, 45 at nom_tt, 27 at min_tt and none at the FF corners. The list has no other check type.
