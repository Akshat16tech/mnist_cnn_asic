# waivers_eco2_2026-09-30

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-09-30; item: WAIVERS.md re-measured on so_ef854d9_eco2: SRAM input hold +0.186 ns and reset synchronizer hold +0.193 ns at 9 corners; evidence_path: docs/evidence/waivers_eco2_2026-09-30/sta_summary.txt; evidence_commit: e6f728c; sha256: d5428b83c982ed6e391b46acbedb4ec08305f31c994cfbc8ff23cc04147a36ce; implementation_commits: e6f728c; cites_runs: so_ef854d9_eco2

## Where the docs cite it

- docs/WAIVERS.md line 13: | LIM-01 | SRAM has only a TT Liberty; all 9 corners time the 11 macros with TT arcs | MAJOR | SRAM setup/hold at SS or FF differs from TT; a hold miss at FF into the SRAM | Worst hold into the 374 SRAM input pins: +0.18
- docs/WAIVERS.md line 14: | LIM-15 / W-SLEW | SRAM addr0/addr1 input slew exceeds the SRAM Liberty max_transition 0.04 ns on all 220 address pins; the SRAM tables stop at 0.04 ns and are flat across slew (setup 0.103 ns, hold -0.056 ns at every p
- docs/WAIVERS.md line 23: | W-RSTSYNC | Recovery/removal on the 2 SET_B pins of the reset synchronizer is not timed (set_false_path from the rst port) | MINOR | Metastable reset release | Only 2 async-pin flops in the design (dfstp_1). Standard 2
- docs/WAIVERS.md line 28: | LIM-14 | 44 unconstrained endpoints | MINOR | An untimed functional path | All 44 are driven by sky130_fd_sc_hd__conb_1 tie cells (constant outputs): 28 s_rdata bits, 2 s_rresp, 2 s_bresp, wmask0 on 11 SRAMs, 1 flop D.
- docs/WAIVERS.md line 30: | LIM-03 | Reset tree skew bounded by inspection | MINOR | Reset deassert reaching domains in different cycles | Synchronous deassert paths are timed: worst setup from the 2 synchronizer flops +20.911 ns (max_ss), worst 

## Files

- README.txt (1575 bytes)
- flop_types.txt (203 bytes)
- rst_summary.txt (738 bytes)
- sta_summary.txt (1464 bytes)
- sta/max_ff_n40C_1v95.log.txt (602 bytes)
- sta/max_ff_n40C_1v95.tcl (1782 bytes)
- sta/max_ff_n40C_1v95_slew.rpt (15043 bytes)
- sta/max_ff_n40C_1v95_sram_hold.rpt (1333 bytes)
- sta/max_ff_n40C_1v95_sram_setup.rpt (3536 bytes)
- sta/max_ss_100C_1v60.log.txt (601 bytes)
- sta/max_ss_100C_1v60.tcl (1782 bytes)
- sta/max_ss_100C_1v60_slew.rpt (16053 bytes)
- sta/max_ss_100C_1v60_sram_hold.rpt (1333 bytes)
- sta/max_ss_100C_1v60_sram_setup.rpt (3535 bytes)
- sta/max_tt_025C_1v80.log.txt (602 bytes)
- sta/max_tt_025C_1v80.tcl (1782 bytes)
- sta/max_tt_025C_1v80_slew.rpt (16053 bytes)
- sta/max_tt_025C_1v80_sram_hold.rpt (1333 bytes)
- sta/max_tt_025C_1v80_sram_setup.rpt (3535 bytes)
- sta/min_ff_n40C_1v95.log.txt (602 bytes)
- sta/min_ff_n40C_1v95.tcl (1782 bytes)
- sta/min_ff_n40C_1v95_slew.rpt (14535 bytes)
- sta/min_ff_n40C_1v95_sram_hold.rpt (1333 bytes)
- sta/min_ff_n40C_1v95_sram_setup.rpt (3536 bytes)
- sta/min_ss_100C_1v60.log.txt (601 bytes)
- sta/min_ss_100C_1v60.tcl (1782 bytes)
- sta/min_ss_100C_1v60_slew.rpt (16053 bytes)
- sta/min_ss_100C_1v60_sram_hold.rpt (1333 bytes)
- sta/min_ss_100C_1v60_sram_setup.rpt (3535 bytes)
- sta/min_tt_025C_1v80.log.txt (602 bytes)
- sta/min_tt_025C_1v80.tcl (1782 bytes)
- sta/min_tt_025C_1v80_slew.rpt (16053 bytes)
- sta/min_tt_025C_1v80_sram_hold.rpt (1333 bytes)
- sta/min_tt_025C_1v80_sram_setup.rpt (3535 bytes)
- sta/nom_ff_n40C_1v95.log.txt (602 bytes)
- sta/nom_ff_n40C_1v95.tcl (1782 bytes)
- sta/nom_ff_n40C_1v95_slew.rpt (14753 bytes)
- sta/nom_ff_n40C_1v95_sram_hold.rpt (1333 bytes)
- sta/nom_ff_n40C_1v95_sram_setup.rpt (3536 bytes)
- sta/nom_ss_100C_1v60.log.txt (601 bytes)
- sta/nom_ss_100C_1v60.tcl (1782 bytes)
- sta/nom_ss_100C_1v60_slew.rpt (16053 bytes)
- sta/nom_ss_100C_1v60_sram_hold.rpt (1333 bytes)
- sta/nom_ss_100C_1v60_sram_setup.rpt (3535 bytes)
- sta/nom_tt_025C_1v80.log.txt (602 bytes)
- sta/nom_tt_025C_1v80.tcl (1782 bytes)
- sta/nom_tt_025C_1v80_slew.rpt (16053 bytes)
- sta/nom_tt_025C_1v80_sram_hold.rpt (1333 bytes)
- sta/nom_tt_025C_1v80_sram_setup.rpt (3535 bytes)
- rst/max_ff_n40C_1v95.log.txt (519 bytes)
- rst/max_ff_n40C_1v95.tcl (1193 bytes)
- rst/max_ff_n40C_1v95_hold.rpt (1232 bytes)
- rst/max_ff_n40C_1v95_setup.rpt (1928 bytes)
- rst/max_ss_100C_1v60.log.txt (519 bytes)
- rst/max_ss_100C_1v60.tcl (1193 bytes)
- rst/max_ss_100C_1v60_hold.rpt (1232 bytes)
- rst/max_ss_100C_1v60_setup.rpt (1814 bytes)
- rst/max_tt_025C_1v80.log.txt (519 bytes)
- rst/max_tt_025C_1v80.tcl (1193 bytes)
- rst/max_tt_025C_1v80_hold.rpt (1232 bytes)
- and 25 more files
