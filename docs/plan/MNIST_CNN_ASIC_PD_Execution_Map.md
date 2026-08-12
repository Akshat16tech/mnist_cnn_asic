# MNIST CNN Accelerator — Physical Design Execution Map
### Open-source RTL-to-GDSII, built to survive a Tier-1 PD interview loop

---

## 0. Read this before anything else

**The governing rule of this entire map:**

> Every phase must produce a **failure**, a **root cause**, a **fix**, and a **measured delta**.

A phase that closed on the first attempt produced nothing. If it passes immediately, tighten the constraint until it breaks. You are not building a chip — you are *manufacturing interview evidence*. The GDS is a by-product.

**The three things an interviewer is silently scoring:**

1. Can you debug something you did not expect? (→ your failure logs)
2. Do you know what the numbers *mean*, not just where they print? (→ your analysis)
3. Could you be productive on day one? (→ your scripting/automation)

**Non-negotiable discipline: one experiment = one variable = one logged result.** If you change utilization and macro placement together, you have learned nothing and you will not be able to answer "why." Every run gets a config file, a run ID, and a row in your results table.

---

## Phase 0 — Make the design hard enough to be worth doing
**Duration: ~1 week. Skipping this phase invalidates everything after it.**

A 15k-instance accelerator with one SRAM has no congestion, no IR drop, no macro problem, and no story. You must scale into the pain.

### Steps

1. **Establish the golden model.** Python/C reference for your CNN. Fixed-point quantization (8-bit weights/activations is standard). Record baseline MNIST accuracy on the full 10k test set. *Every later result gets compared to this number.*
2. **Parameterize the RTL** so array size, data width, and bank count are compile-time knobs. This is what makes Phases 1–5 sweepable instead of one-shot.
3. **Scale until it hurts.** Increase PE array size and SRAM banks until you hit the targets below.
4. **Find your "comfortable" clock** — the fastest period that closes with zero effort. **Then set your real target 25–30% faster than that.** That gap is your entire timing-closure story.
5. **Freeze the baseline run.** Tag it in git. Everything is measured against it.

### Exit gate — do not proceed until all are true

| Metric | Minimum | Why |
|---|---|---|
| Synthesized instance count | > 150k | Below this, congestion and IR are artificial |
| SRAM macros | ≥ 4 (ideally 8) | Macro floorplanning is the core skill this design offers |
| Baseline WNS at target clock | **Negative** | If it's positive, you set the clock too slow |
| Baseline global-route overflow | **Non-zero** | If it's zero, you have no congestion story |
| Post-synth DRC/LVS path | Runs end-to-end | Prove the flow works before adding complexity |

### Deliverables
- `docs/00_design_spec.md` — architecture, dataflow (weight-stationary vs. output-stationary), quantization scheme, memory map
- Golden accuracy number
- Baseline PPA row in your results table
- Screenshot of first-attempt congestion map with hotspots circled

---

## Phase 1 — Floorplan, Macro Placement, PDN, Congestion Closure
**Duration: ~3 weeks. This is the highest-value phase in the entire project.**

This is where PD engineers actually live. For a macro-heavy accelerator, floorplan quality determines 80% of your final PPA.

### 1A. Floorplan / macro placement sweep

Run a **structured sweep**, one variable at a time:

- **Aspect ratio:** 0.7, 0.85, 1.0, 1.2, 1.5
- **Core utilization:** 45%, 55%, 65%, 75%, 85%
- **Macro arrangement:** all-left column · ring around core · top+bottom rows · corner-clustered · interleaved between PE groups
- **Macro orientation:** flip macros so SRAM pins face the consuming logic. *Pin direction is not cosmetic — measure it.*
- **Halo/keepout:** 0, 2, 5, 10 µm
- **Channel width between macros:** enough for PDN straps + routing + buffers. Compute this, don't guess.
- **I/O pin placement:** random vs. grouped-by-bus vs. side-assigned by dataflow

For each run capture: overflow %, total wirelength, WNS/TNS, cell density peak, final DRC count, runtime.

### 1B. Find and fix the congestion hotspot

Your hotspot will almost certainly be one of:
- the **accumulator / adder reduction tree** (many-to-one convergence),
- the **weight broadcast fanout** (one-to-many divergence),
- the **SRAM pin access region** (pins clustered on one macro edge).

Diagnose it properly, then apply fixes and measure each one separately:

| Fix | What it costs you |
|---|---|
| Macro halo / keepout increase | Area |
| Cell padding in the hot region | Area, density |
| Macro rotation for pin direction | Nothing — free win when it works |
| Partial placement blockage | Area |
| Routing blockage on lower metals over macros | Routing resource |
| Density screen / max-density constraint | Placement freedom |
| RTL restructure of the broadcast (see Phase 6) | Latency (one pipeline stage) |

**Target story: "unroutable → 0 DRC."** Take one deliberately bad configuration all the way from thousands of violations to signoff-clean, and document each step.

### 1C. PDN design space exploration

A MAC array is a current hog — this is a genuinely interesting PDN problem, not a textbook exercise.

Build 8–10 PDN variants sweeping: strap **pitch**, strap **width**, which **metal layers** carry the grid, core **ring** width, and macro **PG connection** strategy.

For each, run IR analysis (OpenROAD's PSM: `analyze_power_grid`) and record:
- Worst static IR drop (mV and % of VDD)
- Average IR drop
- Routing resource consumed by the PDN (% of each metal layer)
- Resulting congestion/DRC impact

**Deliverable: an IR-drop vs. routing-resource Pareto curve with a recommended recipe.** Plus an EM sanity check — estimate current density on the top straps and show your widths are defensible.

Explicitly check IR drop **under the macros** and at the **array center** — those are the classic failure spots.

### 1D. Deliverables
- `docs/01_floorplan_pdn.md` — sweep tables, heatmaps, Pareto curve, chosen recipe with justification
- Congestion heatmaps: worst config, intermediate, final
- IR drop maps: baseline PDN vs. final PDN
- `scripts/fp_sweep.py` — the sweep automation itself

### 1E. Questions this phase arms you for
- "Your design is congested at global route. Walk me through your debug." ← *you have lived this*
- "How do you decide PDN strap pitch?"
- "Why does macro orientation matter?"
- "What's the trade-off between utilization and routability?"
- "Where do you expect worst IR drop and why?"

---

## Phase 2 — CTS, MCMM Signoff, and a Hand-Built ECO Loop
**Duration: ~3 weeks.**

### 2A. Clock tree engineering study

A wide, regular PE array is a genuinely interesting CTS problem. Build **three** clock structures on the identical design:

1. Default CTS (TritonCTS)
2. Hand-built H-tree over the PE array
3. Mesh-like or hybrid top-level distribution feeding local trees

Measure for each: global skew, **intra-array skew vs. array-to-control skew** (report separately — this distinction is the whole point), insertion delay, clock buffer count, clock power as % of total, and sensitivity to OCV/CRPR.

Then apply **useful skew** deliberately to fix one specific critical path and show the before/after slack.

Also do: clock gating on idle PE columns (measure the power win), and check that gating cells didn't wreck your skew.

### 2B. Multi-Corner Multi-Mode signoff harness

Your modes are genuinely justified — this isn't a contrived MCMM setup:

| Mode | What it exercises |
|---|---|
| Weight load | SRAM write paths, low activity |
| Inference | Full MAC array, peak activity |
| Scan shift | Long chains, low frequency, **hold-critical** |
| Scan capture | At-speed, setup-critical |

Cross those against every Sky130 corner (ss/tt/ff × temperature × voltage, including the low-temperature corners where **temperature inversion** matters).

**Build your own scoreboard script** that runs OpenSTA across the full matrix and emits a corner × mode table of WNS / TNS / violating-path-count / worst-path-endpoint.

Then answer, from your own data: *which corner is setup-critical, which is hold-critical, and why?* Include the low-temp hold corner and explain temperature inversion in Sky130 in your write-up.

### 2C. Build your own timing ECO engine

Script the loop: parse OpenSTA violations → classify each (setup vs. hold, cell-limited vs. net-limited) → choose a fix (upsize / downsize / buffer insert / Vt swap / detour / useful skew) → apply to netlist → incremental legalization → incremental route → re-verify → repeat to convergence.

Log every iteration: violations remaining, cells touched, area delta, power delta.

**This is the single strongest "I understand timing, not just tools" artifact you can produce.** Show the convergence curve.

### 2D. Deliverables
- `docs/02_cts_mcmm_eco.md`
- Clock tree comparison table + clock tree plots for all three structures
- Full corner × mode signoff matrix (this becomes a slide in your review deck)
- `scripts/eco_engine.py` + convergence plot
- `scripts/mcmm_signoff.tcl`

### 2E. Questions this phase arms you for
- "Which corner is worst for hold and why?" / "What is temperature inversion?"
- "What's the difference between global skew, local skew, and useful skew?"
- "Your setup fix broke hold. Now what?"
- "How does OCV/CRPR affect your clock tree choice?"
- "Walk me through fixing a hold violation without breaking setup."

---

## Phase 3 — Real Power Analysis and Physical-Aware DFT
**Duration: ~3 weeks. Section 3A is the most underrated item in this entire document.**

### 3A. Vector-based power — from real MNIST inference

Almost nobody does this. Do it.

1. Run actual MNIST test images through your gate-level netlist in simulation.
2. Dump VCD/SAIF for the inference window.
3. Annotate **real switching activity** into power analysis (`read_power_activities` in OpenSTA/OpenROAD) instead of a fabricated toggle rate.
4. Report power broken down by: MAC array / SRAM / control / clock tree / leakage.
5. **Find the peak-power cycle** and run IR analysis at that instance-power profile — not at average.
6. Compare *default-toggle-rate power* against *vector-based power* and report the error. That delta is your headline result.

Then close the loop: does your Phase 1 PDN still hold under peak-cycle current? If not, iterate. **That iteration is the story.**

### 3B. Low-power implementation

- **Multi-Vt / multi-library swap:** Sky130 ships hd / hdll / hs / lp / ms libraries. Push non-critical control logic to low-leakage variants while keeping the MAC datapath fast. Report leakage reduction % and the timing cost.
- **Clock gating:** gate idle PE columns for smaller layers. Quantify dynamic power saved.
- **Power gating (hand-built):** header switches, isolation cells, retention flops, always-on region, level shifters. Open tools have weak UPF support — **so implement the intent manually and document the methodology you invented.** "I had no UPF engine so I built the enforcement myself" is an excellent answer.
- Analyze wake-up rush current and in-rush IR impact.

### 3C. Physical-aware DFT

1. Insert scan chains.
2. Do **physical scan reordering** across the regular PE array — measure chain wirelength and congestion before vs. after. On a regular array this produces a visually dramatic before/after image. Use it.
3. **Close hold in scan-shift mode.** This will bite you. Long chains + skew = hold violations everywhere. Fix it with buffer insertion and lockup latches where needed, and document the methodology.
4. Report scan coverage, chain count, chain length balance, and shift-mode frequency achievable.

### 3D. Deliverables
- `docs/03_power_dft.md`
- Power breakdown pie chart (vector-based) + default-vs-vector error table
- Peak-cycle IR drop map
- Leakage reduction table (before/after multi-Vt)
- Scan chain routing before/after images
- Shift-mode hold closure log

### 3E. Questions this phase arms you for
- "How do you get accurate power numbers?" ← *you have a real answer*
- "How do you fix hold violations in scan shift mode?" (extremely common Tier-1 question)
- "What are isolation cells and level shifters for?"
- "Why reorder scan chains physically?"
- "How does peak power differ from average power for IR signoff?"

---

## Phase 4 — Hierarchical Implementation and Signal Integrity
**Duration: ~3 weeks.**

### 4A. Tile-based hierarchical flow

This is how real accelerators are actually built, which gives you enormous credibility.

1. **Partition:** PE tile / accumulator block / SRAM controller / top level.
2. Implement **one PE tile** as a standalone block. Close it. Then generate its abstract views: LEF (physical abstract) + `.lib` (timing abstract).
3. **Replicate** the tile across the top level.
4. Do **top-level assembly**: partition pin placement, feedthrough handling, boundary buffering.
5. **Timing budgeting:** assign budgets to block boundaries using virtual clocks / `set_input_delay` / `set_output_delay`, close blocks against budgets, then verify at top.
6. **Report block-level vs. top-level WNS correlation** — how badly did your budgets lie? Quantify the pessimism.

Compare the hierarchical result against your flat Phase 1–3 result: runtime, PPA, and closure effort.

### 4B. Signal integrity

The weight-broadcast bus running parallel across the array is a textbook aggressor/victim structure. Use it.

1. Extract parasitics with OpenRCX; write SPEF.
2. Identify high-coupling nets (coupling cap ratio to total cap).
3. Apply non-default rules: double width, double spacing, and **shielding on clock and critical broadcast nets**.
4. Quantify delta-delay improvement and glitch reduction.
5. **Report the cost:** routing resource consumed, congestion increase, area impact. Every SI fix is a trade, and naming the cost is what makes you sound experienced.

### 4C. Deliverables
- `docs/04_hierarchy_si.md`
- Block abstract views (LEF/LIB) checked into the repo
- Budget vs. actual correlation table
- Flat vs. hierarchical comparison
- Coupling analysis table, NDR before/after delta-delay

---

## Phase 5 — Signoff Completeness, Verification Closure, and Node Port
**Duration: ~3 weeks.**

### 5A. Signoff items nobody bothers with — do all of them

- **Antenna:** run `check_antennas`, insert diodes, re-verify. Explain the antenna effect in your write-up.
- **Redundant via insertion** — and measure the yield/resistance argument vs. congestion cost.
- **Metal density fill** + density check pass (min and max density per layer).
- **DRC clean in both Magic and KLayout.** They will disagree on some checks. **Explaining *why* they disagree is a genuinely strong answer** — different rule deck interpretations, different check implementations.
- **LVS clean with PG connectivity** and macros properly connected (netgen). Not just logical LVS — power/ground must match.
- **Full-chip GDS assembly** — optionally drop the accelerator into a Caravel-style harness for realistic I/O, ESD, and pad-ring context.

### 5B. Verification closure (this is the "algorithm-to-GDS" proof)

1. **Post-layout gate-level simulation with SDF back-annotation.** Final routed netlist + SDF, MNIST test vectors, `$sdf_annotate` in Icarus Verilog.
2. **Prove accuracy holds.** Your headline claim becomes: *"my post-route, timing-annotated netlist classifies MNIST at X%, identical to the RTL golden model."* Very few people can say that.
3. This will catch real bugs: X-propagation, reset sequencing, hold violations STA missed, SRAM timing model mismatches. **Document every bug it caught** — those are gold.
4. **Formal equivalence (LEC)** at every netlist transformation: RTL → synth → post-CTS → post-ECO, using `eqy`/Yosys. LEC is mandatory in production and essentially absent from open-source projects.

### 5C. Memory subsystem exploration

Unique to accelerator designs — use the advantage:

Hold total SRAM capacity constant, vary the organization: 1 macro vs. 4 banks vs. 8 banks; tall-thin vs. short-wide aspect ratios; different port configurations. Measure congestion, wirelength, power, timing, and area for each.

If you generate your own SRAM with **OpenRAM** and characterize it with ngspice into a `.lib`, you also get the full-stack story: custom memory → characterization → macro integration → signoff. Very few people bridge custom and digital.

### 5D. Advanced node port — ASAP7 (7nm predictive FinFET)

Close the identical RTL in ASAP7 and compare against Sky130:

- PPA delta (the density difference on a MAC-heavy design is dramatic — make the chart)
- FinFET drive quantization (you size by fin count, not width)
- Vt flavor selection: SLVT / LVT / RVT / SRAM trade-offs
- Pin access difficulty and why routing gets harder at advanced nodes
- Multi-patterning / coloring constraints
- Why the same RTL needs different pipelining at each node

**This is the single strongest differentiator on the list**, because Tier-1 companies work at FinFET nodes and most candidates have never seen one.

### 5E. Correlation analysis (do this last, across all your data)

- Pre-CTS vs. post-CTS vs. post-route WNS — how much did each stage lie?
- Global-route overflow vs. actual detailed-route DRC count — how predictive was it?
- Estimated vs. extracted parasitics
- Default-toggle vs. vector-based power (from Phase 3)

Understanding **pessimism and correlation across flow stages** is a mature-engineer trait and makes an excellent closing section.

---

## Phase 6 — The RTL Feedback Loop (runs continuously, documented at the end)

Throughout Phases 1–5, **let physical data change your RTL** — and log every instance:

- Added a pipeline stage in the MAC because the adder tree wouldn't close
- Registered SRAM outputs because pin access was killing timing
- Restructured the weight broadcast into a pipelined tree because the high-fanout net was a congestion source
- Changed bank count because the memory sweep said so
- Re-quantized because a wider datapath wasn't buying accuracy

For each: the physical symptom, the RTL change, the PPA delta, and the accuracy check confirming the algorithm still works.

**Going back to RTL because of physical evidence is senior-engineer behavior.** A dedicated `docs/06_rtl_feedback.md` documenting this is one of the most convincing things in the whole repo.

---

## Phase 7 — Packaging (2 weeks, and it matters more than you think)

A brilliant project that nobody can evaluate in five minutes is a wasted project.

### 7A. The repository

```
mnist-cnn-asic/
├── README.md              ← the 60-second pitch: headline numbers, key images, links
├── rtl/                   ← parameterized, with the RTL-feedback history in git
├── flow/                  ← config-driven, one command per experiment
├── scripts/               ← sweep engine, ECO engine, MCMM scoreboard, report generator
├── results/               ← every run's metrics as machine-readable data
├── docs/                  ← 00–07, one per phase
├── images/                ← heatmaps, IR maps, clock trees, layout snapshots
└── ci/                    ← re-runs the flow, catches regressions
```

**Reproducibility requirements:** one command, deterministic result, versioned tool container, config-driven experiments, auto-generated report. PD is ~70% scripting — this is your "productive on day one" signal.

### 7B. The design review document

Write it in **industry design-review format**, not college-report format:

1. Design overview & specs
2. Floorplan strategy & justification
3. Power plan & IR/EM analysis
4. Placement & congestion closure
5. CTS & clock distribution
6. Routing & SI
7. Timing signoff (MCMM matrix)
8. Power signoff (vector-based)
9. DFT
10. Physical verification (DRC/LVS/antenna/density)
11. PPA summary & scaling curves
12. **Known issues and what I'd do differently**

That last section is the one that makes you sound like an engineer instead of a student. Include it.

### 7C. The results table (your single most valuable artifact)

Every run, every phase, one row. Columns: run ID · config · instances · area · util % · target clk · WNS · TNS · overflow % · DRC · wirelength · dynamic P · leakage P · IR drop · runtime · notes.

Hundreds of rows. When an interviewer asks anything, you open this file.

### 7D. Public artifacts
- GitHub repo with real logs (including failing runs — keep them)
- A written series: one post per phase, each built around a failure and its fix
- A 10–15 min walkthrough video, screen-recorded, showing heatmaps and layout
- A 15-slide review deck you can screen-share in an interview

---

## The PPA scaling deliverable (do this once you're stable, ~Phase 5)

Sweep PE array size — 4×4, 8×8, 16×16, 32×32 — and dataflow (weight-stationary vs. output-stationary), under **fixed** clock and utilization constraints.

Plot: area, power, throughput (inferences/sec), energy per inference, congestion, and closure difficulty vs. array size. Identify where it stops scaling and explain **why** (wire delay? broadcast fanout? memory bandwidth? routing resource?).

**This is what a PPA/PD engineer does for a living, and essentially no fresher has ever produced one.** It's also the most quotable chart in your portfolio.

---

## Master signoff checklist

- [ ] Timing clean across all corners × all modes (setup + hold)
- [ ] DRC clean — Magic **and** KLayout, differences explained
- [ ] LVS clean including PG connectivity and macro connections
- [ ] Antenna clean, diodes inserted
- [ ] Density/fill checks pass
- [ ] Static IR drop within budget at **peak-power cycle**, not average
- [ ] EM current density defensible on straps
- [ ] Post-route GLS with SDF passes functional vectors
- [ ] **MNIST accuracy preserved from golden model to post-route netlist**
- [ ] LEC clean at every netlist transformation
- [ ] Scan coverage reported, shift-mode hold clean
- [ ] SI/crosstalk analyzed, NDRs applied to critical nets
- [ ] Full GDS assembled and viewable

---

## Interview story bank — build these ten explicitly

Each one needs: symptom → data you looked at → hypothesis → experiment → fix → measured delta → what it cost.

1. The unroutable floorplan I made routable
2. The congestion hotspot in the accumulator tree
3. The PDN that failed IR at peak power (and why average power hid it)
4. The clock tree choice and why I picked it
5. The hold violation in scan shift that took me three days
6. The corner I didn't expect to be worst
7. The bug post-layout GLS caught that RTL sim never did
8. The RTL change I made because of a physical result
9. The 7nm port and what surprised me
10. The one thing still broken and how I'd fix it with more time

**If you can tell all ten with numbers, you will out-interview most candidates with referrals.**

---

## Timeline

| Phase | Weeks | Cumulative |
|---|---|---|
| 0 — Make it hard | 1 | 1 |
| 1 — Floorplan / PDN / congestion | 3 | 4 |
| 2 — CTS / MCMM / ECO | 3 | 7 |
| 3 — Power / DFT | 3 | 10 |
| 4 — Hierarchy / SI | 3 | 13 |
| 5 — Signoff / GLS / ASAP7 | 3 | 16 |
| 6 — RTL feedback write-up | (continuous) | 16 |
| 7 — Packaging | 2 | **18** |

**~4.5 months at serious intensity.** If you have less time, cut Phase 4 and Phase 5D — do **not** cut Phase 0, Phase 1, or Phase 3A.

---

## Highest-leverage subset, if you can only do part of it

In priority order:

1. **Phase 1B** — congestion closure (unroutable → clean)
2. **Phase 3A** — vector-based power + peak-cycle IR
3. **Phase 5B** — post-layout GLS proving accuracy preservation
4. **Phase 2B** — MCMM signoff matrix
5. **Phase 6** — RTL feedback loop
6. **Phase 3C** — scan shift-mode hold closure
7. **Phase 5D** — ASAP7 port

Those seven, done *deeply*, carry a full interview loop on their own.

---

## Two honest warnings

**Depth beats breadth, always.** Twenty shallow chapters read as tool operation. Seven deep ones read as engineering. Interviewers probe downward, not across — the moment you can't answer "why did that happen?" three levels down, the whole portfolio collapses. Every single time you're tempted to add a new item, ask instead whether an existing one can go one level deeper.

**The project gets you shortlisted and gives you 40 minutes of material. It does not answer the fundamentals questions for you.** The interview will still go hard at setup/hold derivation, OCV, crosstalk mechanisms, latch-up, antenna physics, EM/IR theory, and STA math. This map is built so that doing the work *teaches* you those answers from your own data — but you must be able to explain the theory behind every number you produce. When you report a 40 mV IR drop, be ready to explain what determines it and what it does to cell delay.

---

*Tooling note: OpenLane 2 / OpenROAD / OpenSTA / Yosys / Magic / Netgen / KLayout / OpenRCX / OpenRAM / ngspice / Icarus Verilog / eqy, on Sky130 (and ASAP7 for the node port). Command names above are indicative — verify exact syntax and flags against current OpenROAD and OpenSTA documentation, since the open-source flow moves quickly.*
