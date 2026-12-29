# Problems found and how they were closed

One row per problem met while taking this block from RTL to signoff. Each row links to the entry that holds the measurement, the wrong first guesses and the evidence files. D-nnn entries are in [DEBUG_JOURNAL.md](DEBUG_JOURNAL.md); REF, DEC and LIM entries are in [DECISIONS.md](../DECISIONS.md).

## Architecture and routing

| Problem | What it turned out to be | Fix and result | Entry |
|---|---|---|---|
| Detailed routing failed | The weights were stored as a ROM in logic. Placement density changed global-route overflow by 9.4 % at best; removing the ROM cut routing demand by 79.1 % on the same die | Weights moved into SRAM macros | D-030, DEC-02 closure |
| Global-route overflow 301,158 | Macro arrangement | Perimeter macro arrangement: overflow 0 | D-027 |
| Timing and area quoted from a run line that described nothing | Hand-made macro abstracts understated SRAM area by 7.25x, and the memories had no timing arcs at all (EXTRA_LIBS unset) | Run line retired; the first run on real macro views gave setup -0.535 ns and hold -0.160 ns at max_ss, the real starting point | REF-04 |
| 64.7 % of all instances were tap cells | Tap distance 7 against the PDK default 13; tap cells add no routing demand | Kept out of routability arguments; flagged as a metric distortion | D-029 |
| "cycle=65773" read as clocks per image | It counts status polls | One image measured as clocks (335,160 then; 350,625 with weights in SRAM) | D-031 |

## Constraints and timing closure

| Problem | What it turned out to be | Fix and result | Entry |
|---|---|---|---|
| Three of four SDC exceptions matched nothing for a whole run, with no failure | A false path through a hierarchical name that flattening destroyed, and two multicycle paths between registers with no path between them | Exceptions removed; every constraint that must bind now raises a Tcl error if it resolves to zero objects | REF-02 |
| An RTL fanout split credited with fixing three setup violations | (* keep *) kept the wire name, synthesis merged the duplicate logic, and the resizer split the fanout | Manual duplicates and buffers removed; fanout left to set_max_fanout 16 and repair_design | REF-01 |
| Hand-sized buffers came out of PnR resized (10 of 12) | DESIGN_REPAIR_REMOVE_BUFFERS stops deletion, not resizing, and the don't-touch list was empty in every run | Hand-instantiated buffers deleted; the RTL instantiates no standard cells | REF-03 |
| The clock input was modelled as a data input driven by inv_2 (1.05 ns at the clock root) | The SDC drove every input, clk included, with the same cell | clk excluded from the drive model and given a 0.15 ns transition; clock-tree slew target 0.5 ns | LIM-20 |
| Setup -30.872 ns at nom_ss mid-flow | A pre-placement number on the unbuffered netlist, carried unchanged because mid-flow steps load only the default corner | Post-route STA at all corners: +1.618 ns; mid-flow ss and ff metrics are never quoted | D-035 |
| Only the tt corners were analysed and repaired | The fast corner was assumed impossible without an SRAM ff Liberty; standalone STA found 949 unrepaired max-slew violations at ss | All 9 corners analysed and repaired from run 8: 949 down to 10 / 2 / 2 | LIM-23 |
| OCV derate covered data cells only | The SDC derated data-path cells, not clock paths or nets | Full derate from run 10; measured first on run 8: worst setup 1.134 to 0.970 ns, hold 0.657 to 0.562 ns, TNS 0 | D-036 |
| 246 slew violations appeared only after routing | Pre-route wire capacitance from the tech LEF was low by a median 2.01x against extraction; wire resistance by 1.14x | Pre-route RC calibrated to extraction for li1 to met5 | D-032, LIM-19 |
| 11 clock branch nets over fanout 14 (worst 23) | The 50 um default cluster diameter, not cluster size | Diameter 100 um, size 13: 0 violators, skew 0.769 ns (was 1.021), 285 clock buffers (was 413) | D-033, LIM-21 |
| 21.9 % of standard-cell area was hold buffers (8,543 cells) | A 0.8 ns global hold margin at global routing (default 0.05 ns), set for input-port violations at a corner hold repair did not cover | Hold repair at 4 corners; margin 0.2 ns, 2.5x the measured 0.076 ns shift from global-route to extracted hold; the layout of record uses 0.15 ns | D-037, D-077 |
| A larger resizer slew margin moved violations instead of removing them | Two weak multi-input drivers (nor4_1, a2111oi_1) met the pre-route target and crossed 0.75 ns after routing, where no repair runs | PnR-only limits 0.6 ns and fanout 10; signoff limits unchanged | D-039, LIM-24 |
| 3,195 hold-fix cells and a 1.40 ns worst hold skew | The skew is the SRAM half-cycle read launched on the falling clk1 edge, padded by the 0.25 ns hold uncertainty; at min_ff all clock sinks lie within 0.8798 to 1.1631 ns and hold cells show no bias toward late capture clocks | No change; the count follows the hold target (SDC 0.25 ns plus a 0.2 ns repair margin at all corners) | D-067 |

## Physical verification and power

| Problem | What it turned out to be | Fix and result | Entry |
|---|---|---|---|
| 47 antenna nets after detailed routing | The flow repairs antennas before detailed routing changes the wires; no post-route step exists | Post-route ECO in OpenROAD: 47 to 1 to 0. It needed -save_guide_updates (else DRT-0218) and a global_connect after each repair (456 floating diode power pins) | D-034, LIM-22 |
| Antenna checker blind to 290 of 328 SRAM-input nets | The SRAM LEF has no antenna gate data, so nets whose only gates are SRAM pins are skipped | Gate area traced through the SRAM SPICE (0.600 and 0.222 um2) and annotated; the longest SRAM-only net goes from unchecked to checked (ratio 177 against 3,872 allowed) | D-038 |
| 41 antenna nets on the final run; swapMaster crashes in OpenROAD | Crash unless Liberty is read first, and in the incremental global-route callback | Two ECO passes with a full global route: antenna 0, setup +1.446 ns, hold +0.089 ns at 9 corners (so_ef854d9_eco2 at 30 ns; the 19 ns signoff is p63_19ns_eco) | D-041 |
| IR drop reported as 0.164 mV | The flow placed ideal sources on every top strap | Re-measured with strap and edge-fed sources: worst 0.773 mV against a 90 mV budget (so_ef854d9_eco2 at 30 ns; 1.338 mV on p63_19ns_eco at 19 ns) | D-040, D-042 |
| Magic DRC on LEF views gave 2,560 nwell.4 errors | An artifact of the tap cell's LEF view | Hybrid Magic DRC: full standard-cell views, SRAM abstracts | LIM-17, LIM-18 |
| The Magic GDS drew the placement boundary (235/4) at 0 to 4,400 um, twice the die | The flow sets the boundary property from internal units while Magic reads it in lambda, so it doubles | Reproduced in a two-cell test (4,400 um as set, 2,200 um with the values halved); the 30 ns layout shipped the KLayout GDS, which has the right boundary. s2b ships the Magic GDS. Magic reads it that way from 8.3.606 on, so it is pinned to 8.3.489 | D-050, D-062 |
| Where does detailed routing start? | After iteration 0: 16,259 violations, 62.6 % shorts, 78.0 % on met1, 0 shorts within 20 um of an SRAM | Marker maps for iterations 0 and 1 from an exact rerun; the violations sit in the logic core between the macros, which the address rework shrinks | D-051 |
| Stopping a guarded run left the simulator running | timeout puts its command in its own process group, so killing the recorded group missed it | Stop every process group in the run's session; documented in scripts/run/README.md | D-052 |
| Did the tests reach every line of the RTL? | No: the clip above 127, result bit 3 and three AXI decoder paths were never reached; the other never-hit points cannot be reached | Real test images that saturate each layer, found with the golden model, plus the missing AXI accesses; line coverage 109 to 113 of 125, and each of the last 12 lines shown unreachable | D-053 |
| Verilator FSM coverage reported nothing | Verilator 5.048 only covers an FSM marked with a metacomment, shown on three small FSMs | A cocotb monitor on the five state registers: every state entered and every transition in the RTL taken | D-053 |
| Did place and route change the logic? | No: the final netlist is equivalent to the synthesis netlist, checked at every flop D and clock pin and every SRAM input; a planted one-gate change is found | Cut both netlists at the 2,583 flops and 11 SRAMs matched by instance name, prove the miter with ABC | D-054 |
| EQY could not compare two netlists of the same design | It pairs nets by name, and place and route splits nets with buffers and renames them | Equivalence by register correspondence instead of net names | D-054 |
| Can the accuracy test fail? | Yes: one fc2 weight byte changed in the RTL weight stream (75 to -66) turns image 1 from 2 into 6, and the test fails on exactly that image | Corrupt only the RTL weight copy; the golden model keeps its own weights | D-055 |
| How small a fault does the accuracy test see? | Only one that changes a digit: the smallest single fc2 weight change that flips exactly one of images 0 to 2 is 141 of 255 | The test compares digits, not logits | D-055 |
| Does the signed-off netlist work with its real delays? | Yes: image 0 gives the golden digit at max_ss and min_ff with 0 X and 0 timing violations from the checks then applied (reset checks added later, see W-GLS-RST); a 12 ns run fires setup violations, so the checks are live | OSS-CVC with the final SDF, after four simulator workarounds each reproduced on a toy | D-056 |
| Why did the zero-delay gate-level run give X? | Zero clock-to-Q ordering race in the specify-branch models; the same models with SDF delays give the right digit | Controlled pair: same netlist, models and image, zero delay vs SDF | D-056 |
| Why did a planted 25 ns clock not fail? | Image 0 never drives STA's four failing endpoints near their worst case: 15.9 ns measured arrival against 24.7 ns allowed | STA under simulation conditions plus measured D arrival | D-056 |
| Could the signoff checks fail at all? | Untested until faults were planted | Planted DRC, LVS and STA faults all caught at the right place | D-048 |
| TNS 0 was assumed, not measured | The standalone table took it from the flow | Measured: 0 at 9 corners, -4.8226 ns on the planted clock fault | D-049 |

## Verification

| Problem | What it turned out to be | Fix and result | Entry |
|---|---|---|---|
| A POOL1 mismatch in simulation | Three measurement bugs; no RTL defect | No RTL change | D-008 |
| The 99.02 % INT8 accuracy described old weights | The weights changed on 2026-08-05 and the report was never regenerated | Re-measured with the bit-exact golden model: 9,903 / 10,000 (99.03 %) | REF-05 |
| Gate-level runs stopped partway | Not a hang (rerun: exit 0 in 971 s); a later stop was Windows going to sleep (event 187) | Guarded launcher and power watcher | D-043 |
| One SRAM read differed between netlist and RTL | Two log lines merged with a test message | Traces equal, 797,895 lines each; netlist digit equal to RTL on 48 of 48 images | D-044 |
| Gate-level runs described as zero delay | Unit-delay flip-flops and latches, no SDF | Wording corrected; SDF simulation of image 0 done later (D-056). Three evidence labels written after D-045 repeated the mistake and are corrected in REF-06 | D-045, REF-06 |
| test_pool failed 3 of 5 after the requantizer pipeline | The monitor filed the last conv1 and conv2 writes, which land two cycles after the FSM issues them, under the next state | Writes within 16 cycles of a conv state filed under it; 5 of 5, RTL unchanged | D-068 |
| The AXI slave needed address and data in the same cycle | Every testbench drove them together, so nothing failed; a standard master is free not to | Holding registers for AW and W, B back-pressure, AR held while R is pending; 4 new tests fail on the old slave; 2,753 flip-flops (+38); the layout of record p119_final_t1550_s2b has the new slave | D-069, DEC-13 |
| CI failed at checkout | The runner's own Node does not start inside the OpenLane image | Steps on the runner, tools through docker run in the pinned image; run 39658578253 passed | D-070 |

## Measurement method

| Problem | What it turned out to be | Fix and result | Entry |
|---|---|---|---|
| One placement run used as a timing number | Placement alone moves worst slack by 0.411 ns at 20 ns | Three-density mean; a gain counts only above 0.411 ns | D-047 |
| SRAM SS and FF timing by flat SPICE | The whole macro does not fit in memory here (11,887 s, then out of memory) | Cheaper deck and a cost probe first; until then the macro is timed with TT data | D-046, LIM-01 |
| RTL vs synthesis netlist equivalence (whole-design sequential check never finished; earlier EQY partial and on another netlist) | Every failing check of the register cut was an unreachable state or a wrong equal-bit partner, not a synthesis difference | Ties and 18 invariants, each proved by induction and at reset; 5,736 checks UNSAT; planted port and FSM faults caught at their sites | D-057, LIM-05 |
| SRAM SS and FF timing by SPICE (trimmed netlist) | Even trimmed to 1,080 of 8,192 cells the macro needs over 200 s per simulated ns and hits 3 GB | Fallback: bounded scaling from the vendor TT library; LIM-01 stays | D-058, LIM-01 |
| Reproduction record said Yosys 0.65 | An untracked host wrapper sends synthesis (`yosys -y`) to Yosys 0.46 in the openlane2 2.3.10 image; the record ran `yosys -V`, which reaches the native 0.65 | Wrapper tracked and pinned by image digest; reproduce_19ns.sh checks 0.46 before the flow and in the synthesis log; all 24 synthesis logs on disk show 0.46 | D-066 |
