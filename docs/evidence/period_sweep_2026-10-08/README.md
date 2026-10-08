# Clock period sweep at 18, 19 and 20 ns, and the SRAM half-cycle read (2026-10-08)

Same RTL (Phase 2) and floorplan (adopted) at every point; each point is a full flow with its own SDC (sweep/sdcP) and
run tag p51_Pns. Signoff numbers: 9-corner flow STA and STA with the SS/FF SRAM estimate libraries (sweep/points.csv).
22 ns was not run (disk space). Decision (2026-10-08): the design is signed off at 19 ns (52.6 MHz).

| period | verdict | worst setup | worst hold | setup with SRAM estimate libs | limiting path | half-cycle slack (SS estimate) | hold buffers | flow runtime |
|---|---|---|---|---|---|---|---|---|
| 18 ns | PASS | +0.946 max_ss | +0.115 max_ff | +0.946 max_ss | input s_wvalid | 2.607 | 726 | 1:10:31 |
| 19 ns | PASS | +2.987 max_ss | +0.097 max_ff | +2.987 max_ss | input s_awvalid | 3.325 | 771 | 1:01:09 |
| 20 ns | PASS | +4.134 min_ss | +0.117 min_ff | +3.783 max_ss | SRAM g_sram[4] dout1 (half-cycle read) | 3.783 | 783 | 1:03:24 |

DRC (KLayout, hybrid Magic), LVS and route DRC are 0 at all three points. Antenna (34 to 35 nets) and SRAM pin slews
(221 to 225 rows) are pre-ECO at these points; the 19 ns database was closed by the post-route ECO in
docs/evidence/eco_19ns_2026-10-08.

## Where the period is set: worst setup path by group (stage_groups, max_ss, ss cells, TT SRAM lib, max SPEF)

| period | register to register | from inputs | to outputs |
|---|---|---|---|
| 18 ns | +2.627 (_28760_ to _29002_) | +0.946 | +6.509 |
| 19 ns | +3.139 (_28760_ to _29002_) | +2.987 | +7.337 |
| 20 ns | +4.165 (u_feat_buf.g_sram[4] to _29068_) | +4.153 | +8.317 |

- Input paths are the worst group at every point. They carry the SDC input delay and hold-fixing delay cells, so their
  slack does not scale with the period: 19 to 18 ns costs 2.04 ns of input slack for 1 ns of period.
- Register to register alone would allow about 15.4 to 15.9 ns (period minus slack: 15.37, 15.86, 15.84 ns), 63 to 65 MHz.
  This is a first-order figure on the same placed cells, not a signed-off period.
- 18 ns would give 5.6 % more throughput, but its limiter is the input-delay assumption and the 19 ns ECO would have to
  be redone. 19 ns keeps the closed ECO (setup +2.934 max_ss after it).

## SRAM half-cycle read

- Floor = period minus twice the half-cycle slack (the read has half a period): 12.786 ns at 18, 12.350 at 19, 12.434 at
  20 (SS SRAM estimate). The old-RTL floor was about 17.09 ns (D-065); its "revisit at 17.1 ns or less" trigger no longer
  applies to this RTL.
- At 19 ns after the ECO the half-cycle slack is +3.085 ns (max_ss, SS estimate, p63_19ns_eco). No pipeline stage and no
  deliberate SRAM clock skew are needed at the signoff period.
- The floor figure assumes the half-cycle path delay does not change when the period shrinks.
