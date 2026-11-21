# AXI4-Lite protocol monitor on the slave of record (2026-11-21)

Test: tb/test_axi/test_axi_protocol.py on rtl/axi/axi_lite_slave.v (sha16 be67ee67a37feaeb), Icarus, cocotb 2.0.1, no RTL change.

A sampler records every channel once per cycle. The monitor checks that B and R keep valid and their payload until ready takes them, that no B comes before an accepted AW and W pair, that no R comes before an accepted AR, and that the slave outputs carry no X or Z after reset. The scoreboard pairs the k-th AW with the k-th W and checks pixel writes (0x8), weight words (0x4) and every read value.

Traffic: 3 seeds of 300 random transactions over addresses 0x0, 0x3, 0x4, 0x8 and 0xC, AW and W each delayed 0 to 3 cycles independently, BREADY and RREADY each high on 60% of cycles.

| Seed | Cycles | Writes | Reads | B handshakes | R handshakes | Faults |
|---|---|---|---|---|---|---|
| 1 | 1,517 | 181 | 119 | 181 | 119 | 0 |
| 2 | 1,462 | 168 | 132 | 168 | 132 | 0 |
| 3 | 1,508 | 177 | 123 | 177 | 123 | 0 |

Can it fail: test_monitor_catches_violations feeds 5 traces with planted faults and all 5 are reported. Two one-line mutants of the RTL, made in scratch (mutants.diff): BVALID cleared without BREADY (b_drop.log) fails 3 of 4 tests; ARREADY allowed while RVALID is high (ar_while_r.log) fails 1 of 4. The real RTL passes 4 of 4 (real.log), again on a rerun and again from tb/test_axi.

Not covered: formal properties, reset in the middle of a transaction, more than one outstanding write.
