# MNIST CNN ASIC — Roadmap to 1%
### Built from the actual audit. Every target is a real number from your `canonical_v2` run.

---

## Where you actually stand

| Dimension | Score | Evidence |
|---|---|---|
| Flow completeness | **9/10** | Steps 01→75, DRC/LVS/antenna/XOR/IR/RCX/fill all run |
| Signoff honesty | **3/10** | 2,372 DRV violations omitted from manifest |
| Functional correctness | **2/10** | 421/1936 conv2 mismatches, test reports PASS |
| Design scale | **3/10** | ~22,223 real logic cells; 4-lane MAC |
| Timing quality | **5/10** | 31.25 MHz; 42% of critical path is repair buffers |
| Analysis depth | **8/10** | MACRO_UNCERTAINTY.md is genuinely excellent |
| Reproducibility | **4/10** | Config points at v1 SDC; canonical run predates v2 |
| **Overall** | **6.5/10** | Strong shell, hollow core |

**Target: 9.5/10.** Reachable in ~16 weeks.

---

## Your measured baseline (freeze this table)

```
Instances (total)          82,636      ← includes filler
  real logic               ~22,223     ← 2,511 FF + 19,210 comb + 502 buf/inv
  timing repair buffers     3,327      ← 15% of real logic
  tap cells                36,873
  antenna diodes           20,009      ← ~1 per net (25,615 nets)
  fill cells              125,857
Macros                          3      (270,000 µm², 43.8% of instance area, NO .lib)
Die                    1319 × 1330 µm
Core utilization            36.06%     (stdcell only: 24.05%)
Clock                       32 ns config / 30 ns SDC  ← MISMATCH
Setup WS (max_ss)           4.909 ns
Hold WS (min_ff)            0.0918 ns  ← below your own 0.1 margin; 0 hold buffers inserted
Max fanout violations        1,182     ← identical at all 9 corners (structural)
Max slew violations          1,188
Disconnected pins               22
Antenna violations               1
IR drop worst              48.5 µV     ← 0.0027% of VDD (fabric-only, macros invisible)
Power                       11.0 mW    ← macro row = 0.000 W
Route DRC                30,648 → 0    in 7 iterations
Throughput            328,650 cyc/img = 10.5 ms = ~95 inferences/sec
Compute utilization           ~15%     (9 MAC cycles per ~60-cycle inner loop)
```

---

# PHASE 0 — Credibility repairs
**2 weeks. Nothing else counts until this is done.**

### 0A. Fix the pooling pipeline (the root cause)

`fsm_controller.v` — `pool_valid_in` fires one cycle before the data arrives, so every pooled output is `max(q0,q0,q1,q2)` for window 0 and `max(q3ᵖʳᵉᵛ,q0,q1,q2)` thereafter.

```verilog
reg pool_rd_pending2;
// in the default assignment block:
pool_rd_pending2 <= pool_rd_pending;
pool_valid_in    <= pool_rd_pending2;
pool_rd_pending  <= 0;
```

Also:
- Reset `pool_ch/pool_row_out/pool_col_out/pool_quad` on the **POOL1→CONV2 exit**, not just at POOL2 `SUB_START` (currently POOL2's first read is address 8 — channel 8 leaking into channel 0).
- Terminate the loop on `pool_all_done` (currently computed and **never used**) instead of the late-arriving datapath `pool_done`, which lets the counters overrun.

**Gate: conv2 sweep must read 0/1936.**

### 0B. Make the test suite capable of failing

- Every mismatch report becomes an `assert`. `log.info` is not a test.
- Write a real unit test for the **live** pooling path (`mp_acc_r` / `mp_feed_cnt` / `pool_rd_pending`). Your only pooling test targets `max_pool`, a module you deleted — `rtl/pooling/` does not exist.
- Add a layer-level regression gate: conv1, pool1, conv2, pool2, fc1, fc2 all compared per-tensor. **Argmax accuracy is not a correctness metric** — it hid a 21.7% error rate.
- Delete `tb/mac_overflow_sat_tb.v` or implement the saturation it tests (`mac_unit` currently wraps).

### 0C. Delete the false claims from your RTL

`fsm_controller.v` contains, twice, `CONFIRMED:` comments asserting *"0/1936 CONV2 mismatches"*. The measured value is 421. An interviewer reading your source and then your log finds a verification claim that isn't true. **This is worse than the bug.** Replace with the real number and the real story.

### 0D. Make the signoff manifest honest

`gen_signoff.py` queries DRC/LVS/antenna and stops. Extend it to report `design__max_fanout_violation__count`, `max_slew`, `max_cap`, `disconnected_pin`, and the layer-level functional result. A manifest that structurally cannot report 2,372 violations is the defect.

### 0E. Fix the provenance chain

- `config.json` → `PNR_SDC_FILE: constraints.sdc` but your audited file is `constraints_v2.sdc`. Point it at v2.
- `CLOCK_PERIOD: 32.0` vs SDC `create_clock -period 30.0`. Pick one.
- `run_track1.sh` targets `golden_v1/52-openroad-fillinsertion/` — that run stops at step 43 and is your **congestion-failure** run. Retarget to `canonical_v2`.
- Re-run `canonical_v2` end to end with the corrected config. Everything downstream references that run ID only.

### 0F. Repo hygiene

`tb/test_top/` is **1.6 GB** (five 155–198 MB trace logs, Verilator `.gch` files, a duplicate MNIST dataset). Add `.gitignore`; if it's in git history, use `git-filter-repo`. Extract the useful content from those logs into `docs/evidence/` first — the filenames (`pool_race_capture`, `conv2_weight_trace`, `mac_dbg_run`) are your debugging narrative.

**Phase 0 deliverable:** one command, one run ID, conv2 at 0/1936, a manifest that reports everything, and `docs/06_bug_hunt.md` telling the pooling story end to end.

---

# PHASE 1 — Scale and speed the design
**3 weeks. This is what converts a control block into a PD vehicle.**

### 1A. Kill the dividers (do this first — 1 week, biggest single win)

```verilog
wire [12:0] c1_base = (pixel_cnt / 10'd26) * 10'd28 + (pixel_cnt % 10'd26);
wire [12:0] c2_base = (pixel_cnt / 10'd11) * 10'd13 + (pixel_cnt % 10'd11);
```

Two full combinational dividers by non-power-of-2 constants, evaluated **every cycle**. Replace with `row`/`col` counters that increment and wrap. Your critical path also runs through `chan_cnt * chan_stride` (13-bit multiply) and `chan_cnt * 9` — pipeline or pre-compute both.

**Measure before and after:** instance count, comb cell count, fmax, critical path startpoint. You are at 31.25 MHz with ~25 ns of path. Target **≥ 70 MHz**.

### 1B. Build a real PE array

Current: `mac_array.v` = 4 hand-instantiated lanes, 48 lines. One tap per cycle, 9 cycles per channel, weights re-fetched from ROM for **every output pixel** → ~15% compute utilization.

Rebuild as parameterized:

```verilog
module pe_array #(
    parameter FILTERS_PAR = 16,   // parallel output filters
    parameter TAPS_PAR    = 9,    // parallel kernel taps
    parameter DW          = 8
) ( ... );
// FILTERS_PAR × TAPS_PAR MACs
// per-filter adder reduction tree over TAPS_PAR products
// weight-stationary register file: load once per filter group, reuse across pixels
```

Three things this buys you, all of which you currently cannot demonstrate:
- **Weight broadcast fanout** — one activation to `FILTERS_PAR` MACs. Real high-fanout net engineering.
- **Adder reduction trees** — genuine setup-critical datapath, not address arithmetic.
- **Structured placement opportunity** — a regular grid to place deliberately vs. letting the placer scatter it.

It also fixes the utilization: weight-stationary removes the 38-cycle PRELOAD per pixel.

**Scale targets:**

| Config | Est. logic cells | Purpose |
|---|---|---|
| 4 × 9 | ~35k | Sanity check the rebuild |
| 8 × 9 | ~70k | Congestion starts appearing |
| **16 × 9** | **~150k** | **Phase 0 gate met** |
| 32 × 9 | ~300k | Stress point for scaling curve |

### 1C. Fix the structural fanout

1,182 fanout violations, **identical at all 9 corners** — structural, not corner-dependent. Root cause: `mac_unit` uses synchronous reset (`if (rst)` inside `always @(posedge clk)`) on all 2,511 flops, plus an `en` net gating every flop. Two nets at ~2,500 fanout against `set_max_fanout 16`.

Options: async reset with a proper reset tree, hierarchical `en` distribution, or explicit pipelined broadcast. **Whatever you choose, document the trade-off** — this is a great interview topic.

### 1D. Decouple from Sky130

`rtl/pdk_stubs/sky130_stubs.v` instantiates `sky130_fd_sc_hd__buf_4/buf_16` directly in `mnist_cnn_top.v` for the reset and `conv_bank_sel` trees. That hard-couples your RTL to one PDK and **blocks the ASAP7 port entirely**. Move to a wrapper with a `` `ifdef `` per PDK.

**Phase 1 gate:** ≥150k logic cells, ≥70 MHz, fanout violations < 50, conv2 still 0/1936.

---

# PHASE 2 — Floorplan, PDN, congestion
**3 weeks. Highest-value PD phase.**

Your current config is a single point: `FP_CORE_UTIL 40`, `FP_ASPECT_RATIO 1.0`, `PL_TARGET_DENSITY_PCT 45`, `FP_PDN_VPITCH/HPITCH 40`, `FP_PDN_VWIDTH/HWIDTH 3.0`, halo 20/20. **You have never swept any of it.**

**Sweep, one variable at a time:** aspect ratio (0.7–1.5) · utilization (45/55/65/75/85) · macro arrangement (column / ring / top-bottom / interleaved) · macro orientation (SRAM pins facing consumers) · halo (0/5/10/20) · I/O pin grouping by bus.

**Congestion:** you already have `docs/case_studies/congestion_failure_golden_v1.log` and the convergence curve `30,648 → 17,370 → 16,046 → 2,471 → 209 → 10 → 0`. **Plot it.** Then deliberately drive a config unroutable and close it again with the new PE array in place — the reduction tree and weight broadcast will give you a real hotspot.

**PDN:** sweep pitch/width/layers, run `analyze_power_grid`, build the IR-vs-routing-resource Pareto. Note your current 48.5 µV is meaningless — 24% stdcell utilization, 6 mA total, 3 µm straps on a 40 µm pitch, macros invisible. At 16×9 PEs the current will be an order of magnitude higher and this becomes a real analysis.

**Antenna:** `DIODE_INSERTION_STRATEGY 4` inserted **20,009 diodes for 25,615 nets** and still left 1 violation. Sweep strategies 0–6, quantify area/capacitance cost vs. violations. Nobody does this.

---

# PHASE 3 — CTS, MCMM, ECO
**3 weeks.**

**CTS:** your clock has 5 levels and **2.24 ns insertion delay**. Also — `CTS_CLK_BUFFERS` lists only `clkbuf_4`/`clkbuf_8`, but your netlist contains `clkbuf_16`. **That config variable is not being honored.** Find out why. Then compare default CTS vs. hand-built H-tree over the PE array; report intra-array skew separately from array-to-control skew.

**MCMM:** you have 9 corners but only one mode. Add scan-shift and scan-capture (Phase 4), plus weight-load vs. inference. Build the corner × mode scoreboard. From your own data, `max_ss_100C_1v60` is setup-worst (4.909 ns) and `min_ff_n40C_1v95` is hold-worst (0.0918 ns) — explain temperature inversion in Sky130 in your write-up.

**Hold:** your hold slack 0.0918 ns is **below your own `PL_RESIZER_HOLD_SLACK_MARGIN` of 0.1**, and `design__instance__count__hold_buffer` = **0**. Nothing flagged it. Investigate why the resizer didn't act, fix it, document it.

**ECO engine:** script the loop — parse violations → classify → fix (resize / buffer / Vt swap) → legalize → incremental route → re-verify. Plot the convergence.

---

# PHASE 4 — Power and DFT
**3 weeks. Section 4A is the most underrated item in this document.**

**4A. Vector-based power.** You have 9 post-route SDFs already in `canonical_v2/55-openroad-stapostpnr/`. Run real MNIST images through the routed netlist, dump VCD, annotate with `read_power_activities`, and report power by block. Find the **peak-power cycle** and re-run IR at that profile. Compare against your default-toggle 11 mW and report the error. Also fix the reporting: `power__leakage__total` = 400 nW is implausibly low and the macro row reads 0.000 W.

**4B. Low power.** Multi-Vt swap (Sky130 hd/hdll/hs/lp/ms) on non-critical control logic. Clock-gate idle PE columns. Hand-build a power-gated domain — headers, isolation, retention, always-on — and document the methodology you invented, since open tools have no UPF engine.

**4C. DFT.** You currently have **none** — `DFT_CDC_SCOPE.md` declares it out of scope. Insert scan, do physical scan reordering across the PE array (dramatic before/after on a regular grid), and close **shift-mode hold**. That last one is among the most common Tier-1 interview questions.

---

# PHASE 5 — Hierarchy and SI
**3 weeks.**

**Hierarchy:** your PE array is now naturally tile-based. Implement one PE tile standalone, generate LEF + `.lib` abstracts, replicate at top, do partition pin placement and timing budgeting with virtual clocks. Report block-vs-top WNS correlation — how badly did the budgets lie? Compare flat vs. hierarchical on runtime and PPA.

**SI:** the weight-broadcast bus running parallel across the array is a textbook aggressor/victim structure. Extract with OpenRCX, identify high-coupling nets, apply NDR (double width/spacing) and shielding on clock and broadcast nets, quantify delta-delay — **and state the routing-resource cost you paid.** Note: `scripts/parse_spef.py` is 1.6 KB and `run_track1.sh` labels it "Crosstalk Analysis." Rename it to what it is — *coupling capacitance screening*. Overclaiming a small honest tool is worse than shipping it.

---

# PHASE 6 — Signoff closure and node port
**3 weeks.**

**6A. Close the macro gap.** This is 43.8% of your area and your own doc says you didn't close it. Options in order: (a) generate real SRAMs with OpenRAM (`pnr/openlane/openram_configs` **doesn't exist** — you never started this); (b) characterize your hand-built macros with ngspice into Liberty; (c) hand-write documented estimate models. Any of the three beats silence. Then re-run STA and report how the numbers moved — **that delta is a fantastic result.**

Also fix the arithmetic in `MACRO_UNCERTAINTY.md`: it says 270,000/642,720 = 42%, but your metrics give instance area 615,709 → **43.8%**. The figure 642,720 appears nowhere.

**6B. Verification closure.** SDF-annotated GLS (you have the SDFs — `run_track1.sh` currently uses `UNIT_DELAY` with no `$sdf_annotate`, so it cannot detect timing failures despite printing *"Check for timing violations"*). Prove MNIST accuracy is preserved from golden model to post-route netlist. Add LEC (`eqy`) at every netlist transformation.

**6C. Remaining signoff items.** 22 disconnected pins — identify and resolve. 1 antenna violation — close it. `route__vias__multicut: 0` — enable redundant vias and measure the trade.

**6D. ASAP7 port.** Only possible after Phase 1D. Close the same RTL at 7nm, compare PPA, discuss FinFET quantization, Vt flavors, pin access, multi-patterning. **Strongest single differentiator on this list.**

**6E. Correlation analysis.** Pre-CTS vs post-CTS vs post-route WNS. Global-route overflow vs actual detailed-route DRC. Default-toggle vs vector-based power. Estimated vs extracted parasitics.

---

# PHASE 7 — Packaging
**2 weeks. Matters more than you think.**

**README with the 60-second pitch.** You currently have none. Headline numbers, three key images, links.

**The results database.** You have ≥8 named runs and **zero comparative tables**. One row per run: config · instances · area · util · clock · WNS · TNS · overflow · DRC · wirelength · power · IR · runtime · notes. This becomes the file you open when asked anything.

**PPA scaling curve.** Sweep PE array 4×9 → 8×9 → 16×9 → 32×9 under fixed clock and utilization. Plot area, power, throughput, energy/inference, congestion, closure difficulty. Identify where it stops scaling and explain why. **No fresher has ever produced one of these.**

**Design review document** in industry format, ending with "known issues and what I'd do differently."

**Publish:** GitHub with real logs including failures, a written series (one post per phase, each built around a failure), a 10–15 min walkthrough video, a 15-slide deck.

---

## Timeline

| Phase | Weeks | Cumulative |
|---|---|---|
| 0 — Credibility repairs | 2 | 2 |
| 1 — Scale and speed | 3 | 5 |
| 2 — Floorplan / PDN / congestion | 3 | 8 |
| 3 — CTS / MCMM / ECO | 3 | 11 |
| 4 — Power / DFT | 3 | 14 |
| 5 — Hierarchy / SI | 3 | 17 |
| 6 — Signoff / GLS / ASAP7 | 3 | 20 |
| 7 — Packaging | 2 | **22** |

**~5 months.** If compressed: Phases 0, 1, 2, 4A, 6B are mandatory. Cut 5 and 6D first.

---

## Your ten interview stories (build each with numbers)

1. **The bug my 99.4% accuracy couldn't see** — layer-level sweep, two-cycle memory latency, why the unit test was dead
2. **The divider in my critical path** — profiling → restructure → 2.2× fmax
3. **1,182 fanout violations identical at every corner** — why structural, how fixed
4. **30,648 DRCs to zero in 7 iterations** — the convergence curve
5. **43.8% of my area had no timing model** — locating, quantifying, then closing it
6. **48.5 µV of IR drop was measuring nothing** — why, and what peak-cycle vector-based analysis showed instead
7. **20,009 diodes for 25,615 nets** — the antenna strategy sweep
8. **Hold slack below my own margin, zero buffers inserted** — root cause
9. **Sky130 vs ASAP7 on the same RTL** — what surprised me
10. **What's still broken and how I'd fix it**

Numbers 1, 2, 5, and 6 are already yours — you just have to finish them.

---

## The honest bottom line

Your flow is Tier-1 credible today. Your design is not. The gap is a pipeline register, ~150 lines of datapath, and the discipline to make your test suite capable of failing.

Fix correctness → scale the array → mine the evidence you already have. That path gets you to 9.5/10, and there is nothing on it you haven't already proven you can do.
