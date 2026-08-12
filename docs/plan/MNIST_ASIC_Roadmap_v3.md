# MNIST CNN ASIC — Roadmap v3 (merged)

**Supersedes** `MNIST_ASIC_Phase_Roadmap_v2.md` and `MNIST_CNN_ASIC_PD_Execution_Map.md`,
both removed from the tree in the same commit that added this file. They are retrievable
from commit `fa313b4`, which exists solely to preserve them. Where they disagreed, the
resolution is recorded inline under **MERGE NOTE**.

Audited against HEAD `2666168` (branch `fix/fc-layer-tap-offset`) on 2026-08-12.

---

## 0. The governing rule

> **Every phase must produce a failure, a root cause, a fix, and a measured delta.**

A phase that closed on the first attempt produced nothing. If it passes immediately,
tighten the constraint until it breaks. You are not building a chip — you are
manufacturing evidence that you can engineer. The GDS is a by-product.

**Non-negotiable discipline: one experiment = one variable = one logged result.**
Change utilization and macro placement together and you have learned nothing, because
you cannot answer "why." Every run gets a config file, a run ID, and a row in the
results table.

**What is silently being scored:**

1. Can you debug something you did not expect? → your failure logs
2. Do you know what the numbers *mean*, not just where they print? → your analysis
3. Could you be productive on day one? → your scripting and automation

**A corollary added by D-008, and it is not optional:**

> **Validate the checker before you trust the number.**

Over 2026-08-11/12, four separate measurement defects produced numbers that read as
RTL faults and were not: an ungated monitor, a positional compare against a transposed
golden, a stale log, and a post-hoc read of a ping-ponged buffer. In the same period
exactly one real RTL defect was found — and it was initially misfiled as a fifth
measurement artifact. Before a golden-model disagreement becomes a bug report, confirm
the probe is gated to the state you think it is, the comparison ordering matches the
RTL's own address convention, the read happens before the data is overwritten, and the
run postdates the fixes you already made.

---

## 1. Where you actually stand

| Dimension | Score | Evidence | Changed since v2? |
|---|---|---|---|
| Flow completeness | 9/10 | Steps 01→75; DRC/LVS/antenna/XOR/IR/RCX/fill all run | no |
| Signoff honesty | 3/10 | 2,372 DRV violations omitted from manifest (0D still open) | no |
| Functional correctness | **5/10 (provisional)** | Per-layer sweep now 0 mismatches CONV1→FC2, but on **one image**, and the tests still cannot fail | **yes — see below** |
| Design scale | 3/10 | ~22,223 real logic cells; 4-lane MAC | no |
| Timing quality | 5/10 | 30 ns / 33.3 MHz constrained, +4.909 ns WNS → ~39.9 MHz implied (D-011); 42% of critical path is repair buffers | no |
| Analysis depth | 8/10 | `MACRO_UNCERTAINTY.md` is genuinely excellent | no |
| Reproducibility | **4/10** | Build breakage fixed (`dabdae9`), but SDC/config provenance still open (0E) | partially |
| **Overall** | **~7/10** | Strong shell, core now correct but barely tested | — |

**Why functional correctness moved.** v2 scored 2/10 on "421/1936 conv2 mismatches."
That figure is **superseded**: current code on current weights reads `CONV2 0/1936`.
The genuine defect found in its place was in `fc_layer.v` (one-cycle-early capture —
a stale product added at the head, the final tap dropped), fixed in `dabdae9`. The
score is *provisional* and capped at 5/10 because the sweep covers a single image and
because `log.info` still cannot fail a test.

**Target: 9.5/10.**

---

## 2. Frozen baseline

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
Clock                       32 ns config / 32 ns SDC   ← now consistent
Setup WS (max_ss)           4.909 ns
Hold WS (min_ff)            0.0918 ns  ← below your own 0.1 margin; 0 hold buffers inserted
Max fanout violations        1,182     ← identical at all 9 corners (structural)
Max slew violations          1,188
Disconnected pins               22
Antenna violations               1
IR drop worst              48.5 µV     ← 0.0027% of VDD (fabric-only, macros invisible)
Power                       11.0 mW    ← macro row = 0.000 W
Route DRC                30,648 → 0    in 7 iterations
Compute utilization           ~15%     (9 MAC cycles per ~60-cycle inner loop)
```

**UNRESOLVED — throughput.** Two figures are in circulation and this merge does *not*
pick one:

| Source | Cycles/img | Latency | Rate |
|---|---|---|---|
| Roadmap v2 baseline; `test_real_mnist` logs | 328,650 | 10.5 ms | ~95 img/s |
| `docs/PROVENANCE.md` (cocotb `test_inference_throughput`, `ee6f716`) | 354,951 | 10.648 ms | 93.9 img/s |

A 26,301-cycle gap (8%) between two numbers both described as measured. Resolve it
before either appears in a deck: identify which testbench and which start/stop events
each counted, and whether one includes AXI image load. Until then, cite neither.

**~~Also unresolved~~ — RESOLVED by D-011 (2026-08-12).** v2 quoted 31.25 MHz (32 ns)
against `PROVENANCE.md`'s 30 ns / 33.3 MHz. Three different quantities were being
conflated, and only two of them are real:

- **30 ns / 33.3 MHz** — the constrained clock. Correct, and now the only one:
  `CLOCK_PERIOD` and `create_clock` agree at 30 ns (D-008 / 0E).
- **≈ 25.09 ns / ≈ 39.9 MHz** — the *implied* maximum from `canonical_v2`'s +4.909 ns
  setup WNS at `max_ss_100C_1v60`. Indicative only; shrinking the period re-runs CTS.
- **31.25 MHz (32 ns)** — **not a measurement.** It is the reciprocal of the constrained
  period of `runs/sweep_32ns`, an abandoned run that stopped at step 43 (detailed
  routing) with no `final/` and no post-PnR STA. It was never an fmax result. **Do not
  cite it.**

---

# PHASE 0 — Credibility repairs
**2 weeks. Nothing else counts until this is done.**

> **MERGE NOTE (decision 1).** Phase 0 stays the roadmap's *credibility repairs*.
> The Execution Map's "scale until it hurts" becomes the **Phase 1 exit gate** — see
> Phase 1. Closure at 22k cells is not the achievement; scaling into real congestion is.

Each item below carries its audited status against HEAD `2666168`.

### 0A. Pooling pipeline — ✅ DONE, gate met
**Status: already done.** The stated gate ("conv2 sweep must read 0/1936") passes:
`CONV2 FULL SWEEP RESULT: 0/1936`, and `POOL2->FC1 INPUT DIFF: 0/400`. The v2
sub-items are moot as written — `pool_rd_pending` exists (`fsm_controller.v:92`, feeding
`pool_valid_in` at :243) and `pool_all_done` is **not** dead (live at :223).

**Residual work:** the gate is proven on **image 0 only**. It is not closed until the
per-layer sweep runs across a sample of images, not one.

### 0B. Make the test suite capable of failing — ⬜ STILL VALID (highest priority in Phase 0)
The sharpest item in either document, and today proved it: `test_single_image_trace`
printed 421 mismatches, then 4/32, then 10/10, and reported `TESTS=1 PASS=1 FAIL=0`
every single time.

- Every mismatch report becomes an `assert`. **`log.info` is not a test.**
- Write a real unit test for the **live** pooling path (`mp_acc_r` / `mp_feed_cnt` /
  `pool_rd_pending`). `tb/test_pool/Makefile:2` still points at
  `rtl/pooling/max_pool.v`; the directory `rtl/pooling/` exists but is **empty**, so
  that testbench cannot build. *(v2 said the directory does not exist — it does; the
  substance of the finding stands.)*
- Add a layer-level regression gate: conv1, pool1, conv2, pool2, fc1, fc2 compared
  per-tensor. **Argmax accuracy is not a correctness metric** — on 2026-08-12 it
  classified correctly with a 10,730 margin while FC1 was wrong on 4 of 32 neurons.
- Delete `tb/mac_overflow_sat_tb.v` or implement the saturation it tests (`mac_unit`
  currently wraps). File still present.

### 0C. False `CONFIRMED:` claims in RTL — ✅ SUPERSEDED
`fsm_controller.v:160` asserts "0/5408 CONV1 mismatches, 0/1936 CONV2 mismatches."
As of 2026-08-12 that claim is **true as measured**. v2's premise ("the measured value
is 421") no longer holds. The principle survives — never write a verification claim
into source that no artifact backs — but the specific repair is closed.

### 0D. Honest signoff manifest — ⬜ STILL VALID
`scripts/gen_signoff.py` contains **zero** occurrences of fanout, slew, cap, or
disconnected-pin; its `design__*` keys cover area, utilization and LVS only. A manifest
that structurally cannot report 2,372 violations is the defect. Extend it to report
`design__max_fanout_violation__count`, `max_slew`, `max_cap`, `disconnected_pin`, and
the layer-level functional result.

**Added by D-008:** the manifest's "Functional regression: MATCH 497 / MISMATCH 3" is
now **stale** — `dabdae9` invalidates it. The regenerated manifest must cite a
post-`dabdae9` run.

### 0E. Provenance chain — ◐ SPLIT
- **Clock mismatch — ✅ done.** `config.json` `CLOCK_PERIOD: 32.0` and
  `constraints.sdc` `create_clock -period 32` now agree.
- **SDC file — ⬜ still valid.** `PNR_SDC_FILE` points at `constraints.sdc`, not
  `constraints_v2.sdc`.
  > **CONFLICT INTERNAL TO v2:** `constraints_v2.sdc` declares `-period 30.0`, so
  > repointing at v2 *re-creates* the clock mismatch the bullet above just closed.
  > Decide which SDC is canonical **and** align `CLOCK_PERIOD` in the same commit.
  > `CLOCK_PERIOD` and `create_clock` are independent and must always move in lockstep.
- **`run_track1.sh` — ⬜ still valid.** Line 16 still targets
  `golden_v1/52-openroad-fillinsertion/`, which is the congestion-failure run that
  stops at step 43. Retarget to the canonical run.
- **Re-run canonical end-to-end — ⬜ expanded by D-008.** Any re-run must be on
  post-`dabdae9` RTL. **`canonical_v2` and `baseline_v3b` both predate the `fc_layer`
  fix**, so every timing/area/power number currently cited describes RTL that no longer
  exists. Everything downstream references the new run ID only.

### 0F. Repo hygiene — ⬜ STILL VALID
`tb/test_top/` is **1.6 GB**, of which **1.4 GB is `.log` files and 19 are still tracked
in git**. Extract the useful content into `docs/evidence/` *first* — the filenames
(`pool_race_capture`, `conv2_weight_trace`, `mac_dbg_run`) are the debugging narrative.
Then gitignore, and use `git-filter-repo` if they are in history.

### 0G. Validate the checkers — 🆕 NEW (from D-008)
Not in either source document. Four measurement defects were found in two days:

| Defect | Symptom it faked |
|---|---|
| `conv1_monitor` gated only on `pool_wr_en_r`, no `fsm_state` term | POOL1 emitting 400 extra activations |
| Positional compare vs. channel-major golden | 617 POOL1 mismatches invariant to RTL edits |
| Stale log (pre-AXI-fix, every image predicts 5) | 617 mismatches, 1752 count |
| Post-hoc read of `bank1` after POOL2 overwrote `[0..399]` | 308/1352 POOL1 mismatches |

Every layer checker must be reviewed for: state gating, address-convention match,
read-before-overwrite, and run recency. A checker that has not been shown to *fail when
the RTL is wrong* is not evidence. Consider fault-injection: perturb one activation,
confirm the checker catches it.

### 0H. Restore the broken build paths — ◐ PARTLY DONE
`rtl/mac/mac_unit_dbg.v` was deleted at `1080aeb` but three build files still named it,
silently breaking `cd tb/test_top && make` **and** `make compile_top` — including the
reproduction recipe D-005 cites for 497/500. Fixed in `dabdae9`.
**Still open:** `tb/test_pool` (see 0B). Audit every Makefile for references to deleted
files; a documented command that cannot run is a credibility defect of the same class
as a wrong number.

### Phase 0 deliverable
One command, one run ID, conv2 at 0/1936 **across a sample of images**, a manifest that
reports everything, tests that can fail, and `docs/00_credibility.md` telling the
pooling *and* `fc_layer` stories end to end.

> **MERGE NOTE (cross-reference fix).** v2 called this deliverable
> `docs/06_bug_hunt.md`, colliding with the Execution Map's `docs/06_rtl_feedback.md`.
> Bug-hunt content belongs to Phase 0 and moves to `docs/00_credibility.md`. See the
> doc map in Phase 7.

---

# PHASE 1 — Scale and speed the design
**4 weeks. This is what converts a control block into a PD vehicle.**

> **MERGE NOTE (decision 1).** The Execution Map's Phase 0 exit gate lands here, and it
> is the real gate of this phase. Its 1 week is absorbed into Phase 1's 3, giving 4.

### Exit gate — do not proceed to Phase 2 until all are true

| Metric | Minimum | Why |
|---|---|---|
| Synthesized instance count | **> 150k** | Below this, congestion and IR are artificial |
| SRAM macros | **≥ 4** (ideally 8) | Macro floorplanning is the core skill this design offers |
| Baseline WNS at target clock | **Negative** | If it is positive, you set the clock too slow |
| Baseline global-route overflow | **Non-zero** | If it is zero, you have no congestion story |
| Post-synth DRC/LVS path | Runs end-to-end | Prove the flow works before adding complexity |
| conv2 sweep | still 0/1936 | Scaling must not break correctness |
| Fanout violations | < 50 | See 1C |
| fmax | ≥ 70 MHz | See 1A |

> **MERGE NOTE (contradiction resolved).** v2 froze a baseline at **+4.909 ns setup**
> and 0 route DRC; the Execution Map demanded **negative** WNS and non-zero overflow.
> These are irreconcilable as gates on the same run, so they are now gates on
> *different* runs: the +4.909 ns `canonical` run is the **frozen reference**, and the
> Phase 1 exit gate governs the **new scaled design**. Find the fastest period that
> closes with zero effort, then set the real target **25–30% faster**. That gap is the
> entire timing-closure story.
>
> **Macro count** also came only from the Execution Map: the design has 3 macros and v2
> never asked for more. Raising to ≥4 is adopted, and it interacts with Phase 6A —
> decide bank count *before* investing in Liberty characterization.

### 1A. Collapse `chan_cnt * chan_stride` (do this first — it owns the critical path)

> **SUPERSEDED BY `docs/DEBUG_JOURNAL.md` D-011 (2026-08-12).** This section previously
> read *"Kill the dividers (do this first — biggest single win)"* and led with
> `c1_base`/`c2_base`. **That premise was never measured and is false.** `pixel_cnt` does
> not appear anywhere in the worst 1000 setup paths of `canonical_v2`. The dividers are
> not the bottleneck. What follows leads with what the STA report actually shows. Do not
> reinstate the old ordering without a measurement that contradicts D-011.

**Measured baseline** — `canonical_v2/55-openroad-stapostpnr`, binding corner
`max_ss_100C_1v60`: setup WNS **+4.9087 ns** at a 30 ns period → critical path
≈ **25.09 ns ≈ 39.9 MHz**.

> The previous text here said *"You are at 31.25 MHz with ~25 ns of path"*. That is
> internally inconsistent — 25 ns is 40 MHz, not 31.25 MHz. Use the measured figure.
> Treat it as indicative, not a closure claim: shrinking the period re-runs CTS, so it
> does not scale linearly.

**Critical path: `u_conv.chan_cnt[2]` → `conv_img_rd_addr_w[11]`, slack +4.909 ns.**
Not an outlier — the twelve worst paths alternate between exactly two startpoints:

- `u_conv.chan_cnt[2]` → `conv_img_rd_addr_w[6..11]`, slacks 4.909 / 5.148 / 5.265 /
  5.597 / 5.606 / 5.766 ns. Monotonic in bit index: an adder carry chain.
- `u_fsm.state[3]` → six endpoints, slacks 5.050 … 5.748 ns.

**The target — `conv_engine.v:109`:**

```verilog
wire [12:0] chan_base_addr = img_base_addr + chan_cnt * chan_stride;
```

`chan_stride` is a 13-bit **runtime port** from the FSM, so this synthesizes as a genuine
4×13 variable multiplier feeding a 13-bit adder — the carry ladder visible in the
`[6..11]` slack ordering above. But it only ever takes two values
(`fsm_controller.v:173`: `assign conv_chan_stride = is_conv2_state_addr ? 13'd169 : 13'd0;`),
so the product is really `is_conv2 ? chan_cnt*169 : 0` with 169 constant. Collapse it to a
constant multiply plus a mux and the variable multiplier leaves the worst path in the
design. Apply the same treatment to the sequential twin at `conv_engine.v:355`.

**Do NOT "fix" `chan_cnt * 9`.** This section used to group the two multiplies together
("pipeline or pre-compute both"). They share the `chan_cnt` startpoint and split
immediately — sibling paths to different endpoints, not the same path:

| | `chan_cnt * chan_stride` | `chan_cnt * 9` |
|---|---|---|
| Expression | `conv_engine.v:109` `chan_base_addr` | `conv_engine.v:121` `chan_wrom_off` |
| Consumers | `:253` → `img_rd_addr` | `:210,212,214,216` → `rom_addr` |
| Sequential twin | `:355` `(chan_cnt+1)*chan_stride` | `:356` `(chan_cnt+1)*9` |
| Endpoint | `conv_img_rd_addr_w[*]` | `rom_addr` |
| In worst 1000 paths? | **yes — all six worst** | **no** |

`chan_cnt * 9` is a constant multiply synthesizing to `(x<<3)+x`. That is why it never
appears, and why the two must not be treated as one item.

**Secondary, same path — ~1.35 ns is fanout repair before any arithmetic.**
`chan_cnt[2]/Q` arrives at 3.16 ns, then passes through two back-to-back fanout-33
buffers (`fanout964` `buf_4`, `fanout963` `clkbuf_8`) and does not reach the first real
gate until 4.54 ns — roughly 5% of the 30 ns budget. Same structural problem as **1C**;
the two interact on this path and should be measured together.

**The dividers are now an area/clarity item, not a timing item.**

```verilog
wire [12:0] c1_base = (pixel_cnt / 10'd26) * 10'd28 + (pixel_cnt % 10'd26);
wire [12:0] c2_base = (pixel_cnt / 10'd11) * 10'd13 + (pixel_cnt % 10'd11);
```

Constant divisors, so Yosys strength-reduces them to multiply-by-reciprocal plus shift;
whatever that costs, it lands with **> 21.9 ns of slack**. `c1_base`/`c2_base` have
exactly one consumer between them (`fsm_controller.v:147` → `img_base_addr`) — and that
leg *is* in the critical path's logic cone, but it is the **short** input to the very
adder the critical path terminates at. `chan_cnt` is the long one.

Still worth doing for area and readability. The replacement carries `pixel_row`/`pixel_col`
registers instead of recomputing the decomposition: reset alongside `pixel_cnt` at all
five reset sites (`fsm_controller.v` lines 229, 273, 281, 359, 537) and wrap at both
increment sites (line 322, wrapping at 675 for CONV1; line 413, wrapping at 120 for
CONV2), after which `c1_base`/`c2_base` collapse to `pixel_row*28 + pixel_col` and
`pixel_row*13 + pixel_col` — constant shift-adds. **But it will not move fmax**, and it
adds a failure mode that does not exist today: `pixel_cnt` is currently the sole source of
truth for that decomposition, and the counters must stay consistent across all seven sites.

**Measure before and after:** instance count, comb cell count, fmax, critical-path
startpoint. **Target ≥ 70 MHz.**

### 1B. Build a real PE array

Current `mac_array.v` is 4 hand-instantiated lanes, 48 lines: one tap per cycle, 9
cycles per channel, weights re-fetched from ROM for **every output pixel** → ~15%
compute utilization.

```verilog
module pe_array #(
    parameter FILTERS_PAR = 16,   // parallel output filters
    parameter TAPS_PAR    = 9,    // parallel kernel taps (3x3)
    parameter DW          = 8
) ( ... );
// FILTERS_PAR × TAPS_PAR MACs
// per-filter adder reduction tree over TAPS_PAR products
// weight-stationary register file: load once per filter group, reuse across pixels
```

Three things this buys that you currently cannot demonstrate:
- **Weight broadcast fanout** — one activation to `FILTERS_PAR` MACs. Real high-fanout
  net engineering.
- **Adder reduction trees** — genuine setup-critical datapath, not address arithmetic.
- **Structured placement opportunity** — a regular grid to place deliberately instead of
  letting the placer scatter it.

It also fixes utilization: weight-stationary removes the 38-cycle PRELOAD per pixel.

| Config | Est. logic cells | Purpose |
|---|---|---|
| 4 × 9 | ~35k | Sanity-check the rebuild |
| 8 × 9 | ~70k | Congestion starts appearing |
| **16 × 9** | **~150k** | **Phase 1 exit gate met** |
| 32 × 9 | ~300k | Stress point for the scaling curve |

> **MERGE NOTE (decision 3).** Sweep axes are **`FILTERS_PAR` × `TAPS_PAR`**, not the
> Execution Map's 4×4 → 32×32. The kernel is 3×3, so `TAPS_PAR = 9` is the physically
> meaningful second axis. All PPA scaling plots (Phase 7) use this parameterization.
> v2's own table mislabelled the 150k row "Phase 0 gate met" — it is the **Phase 1**
> gate, corrected here.

### 1C. Fix the structural fanout
1,182 fanout violations, **identical at all 9 corners** — structural, not
corner-dependent. Root cause: `mac_unit` uses synchronous reset (`if (rst)` inside
`always @(posedge clk)`) on all 2,511 flops, plus an `en` net gating every flop. Two
nets at ~2,500 fanout against `set_max_fanout 16`.

Options: async reset with a proper reset tree, hierarchical `en` distribution, or
explicit pipelined broadcast. **Whatever you choose, document the trade-off.**

### 1D. Decouple from Sky130
`rtl/pdk_stubs/sky130_stubs.v` instantiates `sky130_fd_sc_hd__buf_4/buf_16` directly in
`mnist_cnn_top.v` for the reset and `conv_bank_sel` trees. That hard-couples the RTL to
one PDK and **blocks the ASAP7 port entirely** (Phase 6D). Move to a wrapper with an
`` `ifdef `` per PDK. Note these instances are deliberate and `syn/constraints.sdc`
carries matching exceptions — the wrapper must preserve both.

### Deliverables
`docs/01_scale_and_speed.md` · before/after fmax and cell-count tables · the scaling
config matrix · first-attempt congestion map of the scaled design with hotspots circled

---

# PHASE 2 — Floorplan, PDN, congestion closure
**3 weeks. Highest-value PD phase — this is where PD engineers actually live.**

For a macro-heavy accelerator, floorplan quality determines ~80% of final PPA. Your
current config is a single unswept point: `FP_CORE_UTIL 40`, `FP_ASPECT_RATIO 1.0`,
`PL_TARGET_DENSITY_PCT 45`, `FP_PDN_VPITCH/HPITCH 40`, `FP_PDN_VWIDTH/HWIDTH 3.0`,
halo 20/20.

### 2A. Floorplan / macro placement sweep
One variable at a time:
- **Aspect ratio:** 0.7, 0.85, 1.0, 1.2, 1.5
- **Core utilization:** 45, 55, 65, 75, 85%
- **Macro arrangement:** all-left column · ring around core · top+bottom rows ·
  corner-clustered · interleaved between PE groups
- **Macro orientation:** flip so SRAM pins face the consuming logic. *Pin direction is
  not cosmetic — measure it.*
- **Halo/keepout:** 0, 2, 5, 10, 20 µm
- **Channel width between macros:** enough for PDN straps + routing + buffers.
  **Compute this, do not guess.**
- **I/O pin placement:** random vs. grouped-by-bus vs. side-assigned by dataflow

Per run capture: overflow %, total wirelength, WNS/TNS, peak cell density, final DRC
count, runtime.

### 2B. Find and fix the congestion hotspot
It will almost certainly be one of: the **accumulator / adder reduction tree**
(many-to-one), the **weight broadcast fanout** (one-to-many), or the **SRAM pin access
region** (pins clustered on one macro edge). All three are created by the Phase 1B
rebuild — before it, you have no hotspot worth studying.

| Fix | What it costs you |
|---|---|
| Macro halo / keepout increase | Area |
| Cell padding in the hot region | Area, density |
| Macro rotation for pin direction | Nothing — free win when it works |
| Partial placement blockage | Area |
| Routing blockage on lower metals over macros | Routing resource |
| Density screen / max-density constraint | Placement freedom |
| RTL restructure of the broadcast | Latency (one pipeline stage) — log it in the **RTL Feedback Loop** |

> **MERGE NOTE (cross-reference fix).** The Execution Map's version of this table said
> "see Phase 6", meaning its *RTL feedback* phase. Under this numbering Phase 6 is
> signoff, so the pointer now names the **RTL Feedback Loop (continuous track)**.

**Target story: "unroutable → 0 DRC."** You already have
`docs/case_studies/congestion_failure_golden_v1.log` and the convergence curve
`30,648 → 17,370 → 16,046 → 2,471 → 209 → 10 → 0`. **Plot it.** Then deliberately drive
a config unroutable with the new PE array in place and close it again.

### 2C. PDN design space exploration
A MAC array is a current hog. Build 8–10 PDN variants sweeping strap **pitch**, strap
**width**, grid **metal layers**, core **ring** width, and macro **PG connection**
strategy. For each, run `analyze_power_grid` and record worst static IR (mV and % VDD),
average IR, routing resource consumed per layer, and the congestion/DRC impact.

**Deliverable: an IR-drop vs. routing-resource Pareto curve with a recommended recipe**,
plus an EM sanity check estimating current density on top straps.

Check IR **under the macros** and at the **array centre** — the classic failure spots.
Your current 48.5 µV measures nothing: 24% stdcell utilization, 6 mA total, 3 µm straps
on a 40 µm pitch, macros invisible. At 16×9 PEs the current is an order of magnitude
higher and this becomes real.

### 2D. Antenna
`DIODE_INSERTION_STRATEGY 4` inserted **20,009 diodes for 25,615 nets** and still left 1
violation. Sweep strategies 0–6; quantify area and capacitance cost vs. violations.
Nobody does this.

### Deliverables
`docs/02_floorplan_pdn.md` · sweep tables · congestion heatmaps (worst / intermediate /
final) · IR maps (baseline vs. final PDN) · Pareto curve · `scripts/fp_sweep.py`

### Questions this arms you for
"Your design is congested at global route — walk me through your debug." (*you have
lived this*) · "How do you decide PDN strap pitch?" · "Why does macro orientation
matter?" · "Utilization vs. routability trade-off?" · "Where do you expect worst IR and
why?"

---

# PHASE 3 — CTS, MCMM signoff, hand-built ECO loop
**3 weeks.**

### 3A. Clock tree engineering study
Build **three** clock structures on the identical design: default TritonCTS · hand-built
H-tree over the PE array · mesh-like/hybrid top-level feeding local trees.

Measure for each: global skew, **intra-array skew vs. array-to-control skew (report
separately — this distinction is the whole point)**, insertion delay, clock buffer
count, clock power as % of total, sensitivity to OCV/CRPR. Then apply **useful skew**
deliberately to fix one specific critical path and show before/after slack. Add clock
gating on idle PE columns and confirm the gating cells did not wreck skew.

Your clock currently has 5 levels and **2.24 ns insertion delay**. Also:
`CTS_CLK_BUFFERS` lists only `clkbuf_4`/`clkbuf_8`, but the netlist contains
`clkbuf_16`. **That config variable is not being honored — find out why.** (This is the
same class of defect as the dropped config keys `flow_guard.py --post` was built to
catch. Run it.)

### 3B. Multi-Corner Multi-Mode signoff harness

| Mode | What it exercises |
|---|---|
| Weight load | SRAM write paths, low activity |
| Inference | Full MAC array, peak activity |
| Scan shift | Long chains, low frequency, **hold-critical** |
| Scan capture | At-speed, setup-critical |

Cross against every Sky130 corner including the low-temperature ones where **temperature
inversion** matters. Build your own scoreboard script emitting a corner × mode table of
WNS / TNS / violating-path count / worst endpoint. From your own data,
`max_ss_100C_1v60` is setup-worst (4.909 ns) and `min_ff_n40C_1v95` is hold-worst
(0.0918 ns) — explain why in the write-up.

### 3C. Hold
Hold slack 0.0918 ns is **below your own `PL_RESIZER_HOLD_SLACK_MARGIN` of 0.1**, and
`design__instance__count__hold_buffer` = **0**. Nothing flagged it. Investigate why the
resizer did not act, fix it, document it.

### 3D. Build your own ECO engine
Parse OpenSTA violations → classify (setup vs. hold, cell- vs. net-limited) → choose a
fix (upsize / downsize / buffer / Vt swap / detour / useful skew) → apply → incremental
legalize → incremental route → re-verify → repeat to convergence. Log every iteration:
violations remaining, cells touched, area delta, power delta. **Show the convergence
curve.** This is the single strongest "I understand timing, not just tools" artifact
available to you.

### Deliverables
`docs/03_cts_mcmm_eco.md` · clock tree comparison table + plots for all three ·
full corner × mode matrix · `scripts/eco_engine.py` + convergence plot ·
`scripts/mcmm_signoff.tcl`

### Questions this arms you for
"Which corner is worst for hold and why?" / "What is temperature inversion?" · "Global
vs. local vs. useful skew?" · "Your setup fix broke hold — now what?" · "How does
OCV/CRPR affect your clock tree choice?"

---

# PHASE 4 — Power and DFT
**3 weeks. 4A is the most underrated item in this document.**

### 4A. Vector-based power from real MNIST inference
Almost nobody does this. You already have 9 post-route SDFs in
`canonical_v2/55-openroad-stapostpnr/` (regenerate on the post-`dabdae9` run).

1. Run real MNIST images through the routed netlist.
2. Dump VCD/SAIF for the inference window.
3. Annotate real switching activity (`read_power_activities`) instead of a fabricated
   toggle rate.
4. Report power by block: MAC array / SRAM / control / clock tree / leakage.
5. **Find the peak-power cycle** and re-run IR at that instance-power profile — not at
   average.
6. Compare default-toggle power against vector-based and **report the error. That delta
   is the headline result.**

Then close the loop: does the Phase 2 PDN still hold under peak-cycle current? If not,
iterate — **that iteration is the story.** Also fix the reporting:
`power__leakage__total` = 400 nW is implausibly low and the macro row reads 0.000 W.

### 4B. Low power
Multi-Vt swap (Sky130 hd/hdll/hs/lp/ms) on non-critical control logic — report leakage
reduction % and timing cost. Clock-gate idle PE columns and quantify dynamic saving.
Hand-build a power-gated domain (headers, isolation, retention, always-on, level
shifters) and **document the methodology you invented**, since open tools have no UPF
engine. Analyze wake-up rush current and in-rush IR impact.

### 4C. Physical-aware DFT
You currently have none — `docs/DFT_CDC_SCOPE.md` declares it out of scope.
1. Insert scan chains.
2. **Physical scan reordering** across the regular PE array — chain wirelength and
   congestion before vs. after. On a regular grid this is a visually dramatic image.
3. **Close hold in scan-shift mode.** This will bite. Long chains + skew = hold
   violations everywhere. Fix with buffers and lockup latches; document the method.
   Among the most common Tier-1 interview questions.
4. Report scan coverage, chain count, chain-length balance, achievable shift frequency.

### Deliverables
`docs/04_power_dft.md` · vector-based power breakdown + default-vs-vector error table ·
peak-cycle IR map · multi-Vt leakage table · scan routing before/after images ·
shift-mode hold closure log

---

# PHASE 5 — Hierarchy and signal integrity
**3 weeks.**

### 5A. Tile-based hierarchical flow
The PE array is now naturally tile-based.
1. Partition: PE tile / accumulator block / SRAM controller / top.
2. Implement **one PE tile** standalone and close it; generate LEF + `.lib` abstracts.
3. Replicate across the top level.
4. Top-level assembly: partition pin placement, feedthroughs, boundary buffering.
5. Timing budgeting with virtual clocks / `set_input_delay` / `set_output_delay`; close
   blocks against budgets, verify at top.
6. **Report block-level vs. top-level WNS correlation — how badly did your budgets
   lie?** Quantify the pessimism.

Compare against the flat Phase 2–4 result: runtime, PPA, closure effort.

### 5B. Signal integrity
The weight-broadcast bus running parallel across the array is a textbook
aggressor/victim structure.
1. Extract with OpenRCX; write SPEF.
2. Identify high-coupling nets (coupling cap ratio to total).
3. Apply NDRs: double width, double spacing, **shielding on clock and broadcast nets**.
4. Quantify delta-delay improvement and glitch reduction.
5. **Report the cost** — routing resource, congestion increase, area. Naming the cost is
   what makes you sound experienced.

`scripts/parse_spef.py` is 1.6 KB and `run_track1.sh` labels it "Crosstalk Analysis."
**Rename it to what it is — coupling-capacitance screening.** Overclaiming a small
honest tool is worse than shipping it.

### Deliverables
`docs/05_hierarchy_si.md` · block LEF/LIB abstracts in-repo · budget-vs-actual
correlation table · flat vs. hierarchical comparison · coupling table + NDR delta-delay

---

# PHASE 6 — Signoff closure, verification, node port
**3 weeks.**

### 6A. Close the macro gap
43.8% of your area with no timing model, and `MACRO_UNCERTAINTY.md` says so honestly.
Options in order: (a) generate real SRAMs with **OpenRAM**; (b) characterize the
hand-built macros with ngspice into Liberty; (c) hand-write documented estimate models.
Any of the three beats silence. Then re-run STA and **report how the numbers moved —
that delta is a fantastic result.**

> **FACTUAL CORRECTION.** v2 stated "`pnr/openlane/openram_configs` doesn't exist — you
> never started this." The path was wrong: **`pnr/openram_configs/weight_rom_config.py`
> exists.** Start from what is there.

Also fix the arithmetic in `MACRO_UNCERTAINTY.md`: it says 270,000/642,720 = 42%, but
metrics give instance area 615,709 → **43.8%**. The figure 642,720 appears nowhere.

**Sequencing note:** bank count is decided by the Phase 1 exit gate (≥4 macros). Do not
characterize before that number is final.

### 6B. Verification closure — the algorithm-to-GDS proof
1. **Post-layout GLS with SDF back-annotation.** `run_track1.sh` currently uses
   `UNIT_DELAY` with **no `$sdf_annotate`**, so it cannot detect timing failures despite
   printing "Check for timing violations." Fix that first.
2. **Prove accuracy holds:** "my post-route, timing-annotated netlist classifies MNIST
   at X%, identical to the RTL golden model." Very few people can say that.
3. It will catch real bugs — X-propagation, reset sequencing, hold violations STA
   missed, SRAM model mismatches. **Document every bug it caught.**
4. **LEC (`eqy`) at every netlist transformation:** RTL → synth → post-CTS → post-ECO.
   Mandatory in production, essentially absent from open-source projects.

### 6C. Memory subsystem exploration
Hold total SRAM capacity constant and vary organization: 1 macro vs. 4 banks vs. 8
banks; tall-thin vs. short-wide; port configurations. Measure congestion, wirelength,
power, timing, area for each. If you generate the SRAM with OpenRAM and characterize it
into a `.lib`, you get the full-stack story: custom memory → characterization → macro
integration → signoff.

### 6D. Remaining signoff items
22 disconnected pins — identify and resolve. 1 antenna violation — close it.
`route__vias__multicut: 0` — enable redundant vias and measure the trade. Metal density
fill + min/max density check per layer. **DRC clean in both Magic and KLayout, with the
disagreements explained** — explaining *why* two decks disagree is a genuinely strong
answer. LVS clean including PG connectivity, not just logical LVS.

### 6E. ASAP7 port
Only possible after **1D**. Close the identical RTL at 7 nm and compare: PPA delta
(dramatic on a MAC-heavy design — make the chart), FinFET drive quantization (size by
fin count, not width), Vt flavors (SLVT/LVT/RVT), pin-access difficulty, multi-patterning
and coloring, and why the same RTL needs different pipelining per node. **The single
strongest differentiator on this list.**

### 6F. Correlation analysis
Pre-CTS vs. post-CTS vs. post-route WNS — how much did each stage lie? Global-route
overflow vs. actual detailed-route DRC — how predictive was it? Estimated vs. extracted
parasitics. Default-toggle vs. vector-based power. **Understanding pessimism and
correlation across flow stages is a mature-engineer trait.**

---

# CONTINUOUS TRACK — The RTL feedback loop
**Runs throughout Phases 1–6; written up at the end.**

> **MERGE NOTE (decision 2).** This was the Execution Map's Phase 6. Under the roadmap's
> numbering, Phase 6 is signoff, so this becomes an unnumbered continuous track and its
> deliverable moves from `docs/06_rtl_feedback.md` to `docs/RTL_FEEDBACK.md`, resolving
> the filename collision with v2's `docs/06_bug_hunt.md` (now `docs/00_credibility.md`).

Let physical data change your RTL, and log every instance:
- Added a pipeline stage in the MAC because the adder tree would not close
- Registered SRAM outputs because pin access was killing timing
- Restructured the weight broadcast into a pipelined tree because the high-fanout net
  was a congestion source
- Changed bank count because the memory sweep said so
- Re-quantized because a wider datapath was not buying accuracy

For each: physical symptom → RTL change → PPA delta → accuracy check confirming the
algorithm still works. **Going back to RTL because of physical evidence is
senior-engineer behavior.**

The first entry is already written: `fc_layer.v`'s one-cycle-early capture (D-008) —
found by a layer-level sweep, not by accuracy, because argmax hid it behind a 10,730
margin.

---

# PHASE 7 — Packaging
**2 weeks. Matters more than you think.**

A brilliant project nobody can evaluate in five minutes is a wasted project.

### 7A. Repository
```
mnist-cnn-asic/
├── README.md              ← the 60-second pitch: headline numbers, key images, links
├── rtl/                   ← parameterized, with RTL-feedback history in git
├── flow/                  ← config-driven, one command per experiment
├── scripts/               ← sweep engine, ECO engine, MCMM scoreboard, report generator
├── results/               ← every run's metrics as machine-readable data
├── docs/                  ← 00–07 + RTL_FEEDBACK, one per phase
├── images/                ← heatmaps, IR maps, clock trees, layout snapshots
└── ci/                    ← re-runs the flow, catches regressions
```

**Doc map (collision resolved):**

| Doc | Phase |
|---|---|
| `docs/00_credibility.md` | 0 — pooling + `fc_layer` bug-hunt story |
| `docs/01_scale_and_speed.md` | 1 |
| `docs/02_floorplan_pdn.md` | 2 |
| `docs/03_cts_mcmm_eco.md` | 3 |
| `docs/04_power_dft.md` | 4 |
| `docs/05_hierarchy_si.md` | 5 |
| `docs/06_signoff_gls_asap7.md` | 6 |
| `docs/07_packaging.md` | 7 |
| `docs/RTL_FEEDBACK.md` | continuous track |

**Reproducibility:** one command, deterministic result, versioned tool container,
config-driven experiments, auto-generated report. PD is ~70% scripting — this is the
"productive on day one" signal.

### 7B. Design review document
Industry format, not college-report format: design overview & specs · floorplan strategy
& justification · power plan & IR/EM · placement & congestion closure · CTS & clock
distribution · routing & SI · timing signoff (MCMM matrix) · power signoff
(vector-based) · DFT · physical verification · PPA summary & scaling curves ·
**known issues and what I would do differently**. That last section is what makes you
sound like an engineer instead of a student.

### 7C. The results database — your single most valuable artifact
One row per run: run ID · config · instances · area · util % · target clk · WNS · TNS ·
overflow % · DRC · wirelength · dynamic P · leakage P · IR drop · runtime · notes.
You have ≥8 named runs and **zero comparative tables**. Hundreds of rows. When an
interviewer asks anything, you open this file.

### 7D. PPA scaling curve
Sweep the PE array **4×9 → 8×9 → 16×9 → 32×9** (decision 3) and dataflow
(weight-stationary vs. output-stationary) under **fixed** clock and utilization. Plot
area, power, throughput, energy/inference, congestion, and closure difficulty. Identify
where it stops scaling and explain **why** — wire delay? broadcast fanout? memory
bandwidth? routing resource? **Essentially no fresher has ever produced one of these.**

### 7E. Public artifacts
GitHub with real logs **including failures** · a written series, one post per phase each
built around a failure · a 10–15 min screen-recorded walkthrough · a 15-slide review
deck.

---

## Master signoff checklist

- [ ] Timing clean across all corners × all modes (setup + hold)
- [ ] DRC clean — Magic **and** KLayout, differences explained
- [ ] LVS clean including PG connectivity and macro connections
- [ ] Antenna clean, diodes inserted
- [ ] Density/fill checks pass
- [ ] Static IR within budget at **peak-power cycle**, not average
- [ ] EM current density defensible on straps
- [ ] Post-route GLS with SDF passes functional vectors
- [ ] **MNIST accuracy preserved from golden model to post-route netlist**
- [ ] LEC clean at every netlist transformation
- [ ] Scan coverage reported, shift-mode hold clean
- [ ] SI/crosstalk analyzed, NDRs applied to critical nets
- [ ] Full GDS assembled and viewable
- [ ] **Every cited number traces to a run ID that postdates `dabdae9`**

---

## Timeline

| Phase | Weeks | Cumulative |
|---|---|---|
| 0 — Credibility repairs | 2 | 2 |
| 1 — Scale and speed (incl. scale-until-it-hurts gate) | 4 | 6 |
| 2 — Floorplan / PDN / congestion | 3 | 9 |
| 3 — CTS / MCMM / ECO | 3 | 12 |
| 4 — Power / DFT | 3 | 15 |
| 5 — Hierarchy / SI | 3 | 18 |
| 6 — Signoff / GLS / ASAP7 | 3 | 21 |
| 7 — Packaging | 2 | **23** |
| RTL feedback track | continuous | — |

**~5.5 months.** v2 said 22 weeks, the Execution Map 18; the difference was almost
entirely whether "make it hard" got its own phase. Merged, it is one extra week inside
Phase 1.

### If you must compress

Both source documents agreed on this once renumbered, though the numbering hid it.
**Mandatory:** Phase 0 · Phase 1 · Phase 2 · Phase 4A (vector-based power) · Phase 6B
(GLS accuracy proof). **Cut first:** Phase 5 (hierarchy/SI) and Phase 6E (ASAP7).

Highest-leverage subset if you can only do part, in priority order:
1. Phase 2B — congestion closure (unroutable → clean)
2. Phase 4A — vector-based power + peak-cycle IR
3. Phase 6B — post-layout GLS proving accuracy preservation
4. Phase 3B — MCMM signoff matrix
5. RTL feedback track
6. Phase 4C — scan shift-mode hold closure
7. Phase 6E — ASAP7 port

Those seven, done *deeply*, carry a full interview loop on their own.

---

## Interview story bank

Each needs: symptom → data you looked at → hypothesis → experiment → fix → measured
delta → what it cost.

1. **The bug my 99.4% accuracy could not see** — layer-level sweep, two-cycle memory
   latency, why the unit test was dead
2. **Four broken checkers and one real bug** — how I learned to validate the instrument
   before believing the measurement (D-008)
3. **The bottleneck that wasn't the divider** — the obvious suspect (two combinational
   dividers) versus what STA actually showed (`pixel_cnt` absent from the worst 1000
   paths; `chan_cnt * chan_stride`, a multiply by a port that only ever holds two values,
   owning all six worst paths). Measure before you restructure — D-011
4. **1,182 fanout violations identical at every corner** — why structural, how fixed
5. **The unroutable floorplan I made routable** — 30,648 DRCs to zero in 7 iterations
6. **43.8% of my area had no timing model** — locating, quantifying, then closing it
7. **48.5 µV of IR drop was measuring nothing** — what peak-cycle vector analysis showed
8. **20,009 diodes for 25,615 nets** — the antenna strategy sweep
9. **Hold slack below my own margin, zero buffers inserted** — root cause
10. **The corner I did not expect to be worst** — temperature inversion in Sky130
11. **The bug post-layout GLS caught that RTL sim never did**
12. **Sky130 vs. ASAP7 on the same RTL** — what surprised me
13. **What is still broken and how I would fix it**

Stories 1, 2, 3, 6 and 7 are already yours — you only have to finish them.

---

## Two honest warnings

**Depth beats breadth, always.** Twenty shallow chapters read as tool operation; seven
deep ones read as engineering. Interviewers probe downward, not across — the moment you
cannot answer "why did that happen?" three levels down, the whole portfolio collapses.
Every time you are tempted to add an item, ask instead whether an existing one can go a
level deeper.

**The project gets you shortlisted and gives you 40 minutes of material. It does not
answer the fundamentals for you.** The interview will still go hard at setup/hold
derivation, OCV, crosstalk mechanisms, latch-up, antenna physics, EM/IR theory, and STA
math. This map is built so the work *teaches* you those answers from your own data — but
you must be able to explain the theory behind every number you produce. When you report
40 mV of IR drop, be ready to explain what determines it and what it does to cell delay.

---

## The honest bottom line

Your flow is Tier-1 credible today. Your design is not, and until 2026-08-12 your
*measurements* were not either. The gap is a scaled PE array, ~150 lines of datapath,
and the discipline to make your test suite capable of failing.

Fix correctness → prove the checkers can fail → scale the array → mine the evidence you
already have.

---

*Tooling: OpenLane 2 / OpenROAD / OpenSTA / Yosys / Magic / Netgen / KLayout / OpenRCX /
OpenRAM / ngspice / Icarus Verilog / Verilator / cocotb / eqy, on Sky130 (and ASAP7 for
the node port). Command names are indicative — verify flags against current
documentation, since the open-source flow moves quickly.*
