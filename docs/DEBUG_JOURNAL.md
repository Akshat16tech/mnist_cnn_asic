
---

### D-003 — CLOSED — 497/500 (99.4%) on corrected RTL
Final regression: `/tmp/pool_fix_check.log`, cocotb's own assertion output.
3 mismatches: image 340 (true 5, pred 3), 449 (true 3, pred 5), 460 (true 5, pred 9).
All visually-adjacent digit confusions, consistent with expected quantization
noise at 99.02% INT8 baseline, not a functional defect.

### D-005 — CLOSED — 98/98 deleted, 497/500 is now real and sourced
`docs/PROVENANCE.md` updated. Number traces to the log above, reproducible
via `cd tb/test_top && make`.

### D-007 — canonical_v2 replaces both historical runs
Fresh PnR on commit `1080aeb` (BUG-004-fixed RTL) + committed config
(`a6c2fbb`). Result: setup WNS +4.909 ns, hold WNS +0.0918 ns, antenna 1/1,
82,636 instances, 1.75 mm² die -- matches `antenna_fix_attempt`'s PPA
almost exactly. The pooling correctness fix cost nothing in PPA.
LVS/Magic DRC/KLayout DRC/route DRC all 0. This is the first canonical
run this project has had.

### D-008 — 2026-08-11 — CLOSED — the "POOL1 mismatch" was three measurement bugs, not an RTL defect
No RTL was changed. Nothing was found wrong with the hardware. What follows is
the record of how an apparent POOL1 defect dissolved under inspection, including
one wrong inference of mine that was asserted before it was checked.

**The starting claim.** `logs/sim_pool1.log` reports, for image 0:
`POOL1 rtl_count=1752 golden_count=1352`, `mismatches=617`, first five all
`(i, rtl=2, golden=10)`. This was cited as live evidence of a POOL1 fault.

**Wrong inference, now retracted.** I observed 1752 - 1352 = 400, noted that 400
is exactly `pool_total` for POOL2 (`mnist_cnn_top.v:350-357`), and concluded that
POOL1 was emitting 400 more activations than expected — "a sequencing/addressing
symptom, not a value-arithmetic one." That was written into `repo-notes.md` as a
finding. **It is wrong.** I had the coincidence in hand and drew the causal arrow
outward at the RTL without first checking the instrument that produced the number.
The correct reading was available at the time and I did not look.

**Bug 1 — the collector is not gated to POOL1.** `sim_top/test_top.py:172-181`
(`conv1_monitor`, which fills `pool1_vals`) gates on exactly one condition:

    if int(dut.pool_wr_en_r.value) == 1:

There is no `fsm_state` term. `pool_wr_en_r` comes from `pool_wr_en_reg` in the
single inline pooling always-block at `mnist_cnn_top.v:359-402`, which serves both
pooling passes — only `pool_total` changes between them. The list therefore holds
POOL1's 1352 writebacks followed by POOL2's 400. **1752 = 1352 + 400 by
construction.** The count gap was the checker, and the "400 extra activations"
reading was an artifact of my own making.

**Bug 2 — the value comparison is positional against a transposed golden.**
`test_top.py:321` does `got = pool1_vals[:len(gold)]` and compares by index. POOL1
completes before POOL2 begins, so the truncation does isolate POOL1 samples and the
617 is not POOL2 contamination — but the comparison is arrival-order versus a
channel-major golden file, while the RTL writes pixel-major/channel-minor
(`addr = pixel*8 + ch`). `pool_monitor`'s own docstring (`test_top.py:151-159`)
already records this exact pattern producing "98 mismatches, unchanged across three
separate RTL edits." The address-keyed `pool_monitor` exists as its replacement.
The `ADDR-MAPPED` and `SORTED` diagnostics that would have settled it (lines
328-372) appear nowhere in the log.

**Bug 3 — the log predates every relevant fix.** Decisive, and it makes bugs 1 and
2 moot. Every one of the 10 images in that run predicts 5 — images labelled
7, 2, 1, 0, 4, 9, 6, 3, 8 included — and only image 6 "passes", because its label
happens to be 5. That is the AXI-handshake signature of `4fe712a` / `180a1eb` /
`43ef146`. The run also predates the stale-`weights_all.hex` fix (`1c1f4ca`) and
the `feature_buffer` 4096→8192 fix (`ee6f716`). Same image, same testbench,
same cycle count, opposite result:

| Source | Image 0 | Cycles |
|---|---|---|
| `logs/sim_pool1.log` | label=7 predicted=5 FAIL | 328,650 |
| `docs/rtl_accuracy_10of10.json` | label=7 predicted=7 PASS | 328,650 |

The POOL1 numbers describe a chip being fed an image that never arrived.

**Status.** There is no demonstrated live POOL1 mismatch. The conv bias path had
already been eliminated as a cause by earlier work and stays eliminated — but note
that the thing it was competing to explain does not currently exist as a
reproducible defect.

**Collateral: mtime is not provenance here.** `sim_pool1.log` is stamped
2026-08-10 22:10, three minutes *after* `ee6f716`, yet holds pre-fix content —
much of `logs/` shares that exact timestamp from a bulk restamp. Date a log by its
content, not its mtime.

**Contrast — `docs/evidence/mismatch_extract.txt` passes the same audit.** Checked
with the identical method and it holds up. CONV1 `0/5408` bit-exact against a
golden recomputed live from `dut.u_weight_rom.rom` / `dut.u_bias_rom.mem`, which is
impossible under `43ef146` or `1c1f4ca`; its monitor at
`tb/test_top/test_single_image_trace.py:268-273` is both state-gated
(`if state == ST_CONV1`) and address-keyed, so neither Bug 1 nor Bug 2 applies; and
it lacks the `POOL1 HW-vs-GOLDEN` line added by the current uncommitted working-tree
edit, bounding it to at-or-after `ee6f716`. The every-image-predicts-5 test is
structurally inapplicable to it — `TESTS=1`, one image, zero `predicted=` lines.
**CONV1 0/5408 is citable.** Its companion figure `CONV2 421/1936` is real but
*unattributed*: line 652 builds the CONV2 golden from `golden_pool1`, the software
pooling result rather than the hardware's, so an upstream POOL1 divergence would be
inherited and counted as a CONV2 fault. The uncommitted diff adds the
`POOL1 HW-vs-GOLDEN: N/1352` check that separates the two; it has not been run.
*(Superseded 2026-08-12 — see continuation below: it was run, CONV2 is now 0/1936,
and the POOL1 check turned out to be broken in a fourth way.)*

**Lesson.** Two of the three bugs were in the measuring apparatus and the third was
in the age of the data. Before treating a golden-model disagreement as an RTL
defect: confirm the probe is gated to the state you think it is, confirm the
comparison ordering matches the RTL's own address convention, and confirm the run
postdates the fixes you already made.

---

#### D-008 continued — 2026-08-12 — the check was run; full stage sweep

**Build breakage found first.** `tb/test_top` could not build at all:

    No rule to make target '.../rtl/mac/mac_unit_dbg.v', needed by 'sim_build/Vtop.mk'

`rtl/mac/mac_unit_dbg.v` was deleted from the tree and from git tracking (last
present at `1080aeb`) but three build files still named it: root `Makefile` lines
24 and 41, and `tb/test_top/Makefile:9`. So both `cd tb/test_top && make` and
`make compile_top` were dead — including the exact reproduction recipe D-005 cites
for 497/500. The three dead references were removed; a clean rebuild then ran to
completion (`exit=0`, 30 s). No other change was made to reach this result.

**Run.** `cd tb/test_top && make clean && make MODULE=test_single_image_trace`,
2026-08-12, on pinned MNIST test index 0, true label 7.

| Stage | Result | Verdict |
|---|---|---|
| CONV1 | 0/5408 | clean |
| POOL1 | *308/1352* | **measurement artifact** |
| CONV2 | 0/1936 | clean |
| POOL2 | 0/400 | clean |
| FC1 | 4/32, all −1 LSB | **real divergence** |
| FC2 | 10/10 | **cascade from FC1** |

**The new POOL1 check is itself broken — bug 4, same family.** It reads
`dut.u_feat_buf.bank1[a]` *after the whole inference finishes*. The banks
ping-pong: POOL1 fills bank1[0..1351], CONV2 writes bank0, then POOL2's `SUB_START`
(`fsm_controller.v:428-429`) sets `act_wr_bank<=1; act_wr_addr<=0` while
`pool_wr_addr_reg` resets to 0 (`mnist_cnn_top.v:373-377`) — so **POOL2 overwrites
bank1[0..399]**. The check inspects the pong. 308 < 400 (the other ~92 coincide,
mostly zeros) and all printed mismatches fall in `a=0..20`. Decisive corroboration
in the same run: CONV2 `0/1936` is computed from `golden_pool1` and read by hardware
out of that same bank1 — if POOL1 had written 308 wrong values, CONV2 could not have
matched on all 1936 outputs. **POOL1 is clean.** The 308 is not a defect and must
not be re-opened as one.

**`CONV2 421/1936` is superseded, not merely unattributed.** Current code, current
weights: `0/1936`. The extract's run also differs in sim time (4,020,790 ns vs
3,612,390 ns), so it differed in more than the added POOL1 block. Do not cite 421.

**FC2 `10/10` is one fault counted ten times.** Its golden is built from
`golden_fc1_full` (software FC1), and every FC2 neuron sums all 32 FC1 activations,
so four 1-LSB input errors perturb all ten outputs. Bound: 4 × |w| ≤ 508; observed
deviations 14, 49, 90, 51, 15, 236, 123, 105, 79 all fall inside it. No FC2 defect.

**FC1 is the one real finding.** Raw accumulators run low:

    neuron  0: golden 30016  rtl 29137  (−879)  -> 42 vs 41
    neuron  4: golden 25450  rtl 25324  (−126)  -> 36 vs 35
    neuron 16: golden 10592  rtl 10448  (−144)  -> 15 vs 14
    neuron 30: golden 36766  rtl 36670  ( −96)  -> 52 vs 51

Requant is not the culprit: `29137*11882>>23 = 41` and `30016*11882>>23 = 42`, so
the sampled accumulator is exactly the one that produced the written byte. The
divergence is in accumulation. Note −96/−126/−144 are far under one LSB of `>>23`
— those neurons flipped only because golden sat just above an integer boundary,
which implies the accumulator is slightly low on many neurons and only four crossed
a rounding edge. FC1's capture is sound (`test_single_image_trace.py:261`, live off
the write bus, state-gated `ST_FC1`, address-keyed), so this survives the failure
modes above. Magnitude is negligible end-to-end: this run predicts 7 on label 7
with scores `[-6544,-3855,-92,103,-7293,-5090,-14016,10934,-5044,204]` — a 10,730
margin. Consistent with 497/500.

**~~Bug 5 — the FC1 tap trace is one cycle out of phase.~~ RETRACTED 2026-08-12.**
I logged `Total real tap mismatches: 397` as a monitor defect — "a one-cycle lag
consistent with `weight_rom`'s registered read", not a datapath fault. **That
attribution was backwards.** The monitor is faithful. `rtl_w[i] == gold_w[i-1]`
because *the RTL itself* is shifted by one, which is the real defect and is
described below. The only part of that paragraph that held is that the unshifted
compare cannot localise the 879. After five genuine measurement artifacts in two
days I had formed a habit of reaching for "the checker is wrong" first, and applied
it to the one trace that was telling the truth.

**FC1 root cause — localised exactly, `fc_layer.v`.** Re-running the deep trace with
the comparison phase-corrected (trace entry 0 treated as a stale bus sample, entry
`k` compared against golden tap `k-1`):

    SPURIOUS TAP 0 (stale bus, not a real tap): req_cnt=2 w=-87 a=9 product=-783
    PHASE-CORRECTED total tap mismatches: 0
    Highest golden tap index captured: 398; NEVER captured: [399]
    DROPPED TAP 399: w=16 a=6 product=96
    LOCALISATION: golden=30016 + stale(-783) - dropped(96)
                = predicted_rtl 29137   actual_rtl 29137   EXACT MATCH

**879 = 783 + 96.** All 399 comparable taps match golden exactly — multiplier,
weights, activations and addressing are all correct. The defect is one spurious
product at the head and one real product dropped at the tail:

- `fc_layer.v:135` documents "captures the data for index (req_cnt-2) … once
  req_cnt>=2", but `fc_layer.v:151` reads `if (req_cnt >= 11'd1)`. `weight_rom` is
  registered and `rom_data_d1` adds a second stage, so index 0's weight only
  reaches `rom_data_d1` at `req_cnt==2`. Capturing at 1 latches stale bus data and
  pulses `mac_valid`, accumulating a junk product.
- Termination at `fc_layer.v:157` is `req_cnt == input_len`, so the last capture is
  at `req_cnt==400` = tap **398**. Tap 399 is never captured.

Fixing needs both halves — capture at `>= 11'd2` *and* run to `input_len + 1` —
since changing only the first would drop tap 0 as well.

**`fc_layer` is shared, so FC2 carries the same defect** at `input_len=32`. This
revises the cascade claim above: the ≤508 bound still holds and cascade is still
part of FC2's `10/10`, but FC2 also has its own stale-plus-dropped error, and the
two cannot be separated without tracing FC2's taps the same way.

**Every accuracy figure for this design was measured with this bug present** —
497/500, the 10/10, and the `baseline_v3b` GDS. Any fix invalidates that regression
baseline until it is re-run.

#### D-008 continued — 2026-08-12 — 0H: `tb/test_pool` retargeted, and shown to fail

The design had **zero pooling tests**. `tb/test_pool/Makefile:2` pointed at
`rtl/pooling/max_pool.v`, deleted after being confirmed dead, leaving `rtl/pooling/`
an empty directory — so the testbench could not even build. That gap is what let the
POOL1 confusion above run for two days.

Retargeted at the live inline path (`mp_acc_r` / `mp_feed_cnt` / `pool_out_captured_r` /
`pool_wr_en_r` in `mnist_cnn_top.v`). The logic is not a module, so the tests elaborate
the full top and monitor the pooling **write bus**. Expected values are computed from
the conv values *the RTL itself wrote*, not from a software conv model, so a conv bug
can neither fail nor pass these tests — they test pooling only. All four failure modes
catalogued above are avoided by construction: writes bucketed by `fsm_state` and
separated by `pool_wr_en_r`; every comparison keyed by the RTL's own `pool_wr_addr_r`;
values captured on the write bus at the cycle written, never read back out of
`feature_buffer` after POOL2 has overwritten `bank1[0..399]`.

Clean run: **`TESTS=5 PASS=5 FAIL=0`**, capture `conv1=5408 conv2=1936 pool_writes=1752`.

**Fault injection — the tests were shown to fail.** A checker never demonstrated to
fail is not evidence. `mnist_cnn_top.v:382` was temporarily changed to
`2'd2: mp_acc_r <= mp_acc_r;`, dropping sample 2 of every 4-sample window, and the
suite rerun:

| Test | Result | Assertion |
|---|---|---|
| `test_pool_write_counts_and_addresses` | PASS | — (count/addressing unaffected by the fault) |
| **`test_pool1_reduces_conv1_correctly`** | **FAIL** | `assert not bad` → `POOL1: 61/1352 windows wrong` |
| **`test_pool2_reduces_conv2_correctly`** | **FAIL** | `assert not bad` → `POOL2: 38/400 windows wrong` |
| `test_stimulus_exercises_all_four_positions` | PASS | — (property of the image, not the RTL) |
| `test_pool_outputs_within_relu_clip_range` | PASS | — (dropped sample cannot leave `[0,127]`) |

`TESTS=5 PASS=3 FAIL=2`. First mismatches POOL1 `(addr, expected, rtl)`
`[(30,60,45), (31,27,17), (49,76,49), (54,4,0), (72,10,0)]`; POOL2
`[(1,4,0), (7,12,9), (9,22,0), (34,5,0), (68,7,0)]` — RTL strictly below expected in
every case, the correct signature for a dropped sample in a max reduction. Three tests
passing is the point: the suite discriminates rather than failing loudly on everything.

**The fault corrupted only 61 of 1352 POOL1 windows — 4.5%.** A defect that narrow is
invisible to argmax, which is exactly why this test had to exist. The injection was
reverted and `rtl/` verified clean against `c74c612` before committing; the faulted
`sim_build` was cleared so no stale binary can reproduce those failures.

**Stimulus adequacy is asserted, not assumed.** POOL1 window-max position histogram for
image 0 is `{0: 1130, 1: 63, 2: 71, 3: 88}`. Position 0 dominates because MNIST borders
are flat and ties resolve to the first index, but 222 windows take their maximum from
positions 1-3. Had the image been degenerate, the two reduction tests could have passed
against an accumulator wired to a single sample — the precise defect the deleted
`max_pool.v` had, with `acc_in_1..3` hardwired to 0.

#### D-008 continued — 2026-08-12 — 0E: one SDC, and three exceptions that never applied

There were two constraint files. `config.json` pointed at `syn/constraints.sdc` (v1 content);
the audited, corrected `syn/constraints_v2.sdc` was referenced by **nothing** and had never
been used by any run. Two SDCs with different clock periods, one of them dead, is a provenance
defect in its own right. v2's content is now merged into `constraints.sdc` and v2 is retired —
one SDC, recoverable from history.

**The three exceptions removed were inert, and this was proven rather than assumed.**
`canonical_v2` ran with v1, all three present. Its own `warning.log`:

    [STA-0361] net 'u_rst_sync/sync_ff[0]' not found.       x78
    [STA-0471] no valid objects specified for -from.       x156
    [STA-0473] no valid objects specified for -to.         x156
    [STA-0472] no valid objects specified for -through      x78

- `set_false_path -through [get_nets {u_rst_sync/sync_ff[0]}]` — the hierarchical name does not
  survive `SYNTH_HIERARCHY_MODE: flatten`. The port-based `set_false_path -from [get_ports rst]`
  was already present alongside it in v1 and is what actually covers the reset tree; it is kept.
- `set_multicycle_path 4 -setup` / `3 -hold`, `s1_weight` → `s3_acc` — no such path exists.
  `mac_unit.v` has two register stages: `s1_weight` (:32) → `s2_product <= s1_weight*s1_act`
  (:34) → `s3_acc <= s3_acc + s2_product` (:38). Nothing both starts at `s1_weight` and ends at
  `s3_acc`, hence 156 `-from` and 156 `-to` "no valid objects" warnings.

So **canonical_v2's +4.909 ns worst setup slack was measured with these exceptions present but
contributing nothing.** Removing them cannot move timing. The only substantive change in the
merged file is `set_driving_cell` on all inputs, which makes input paths *harder*.

`repo-notes.md` claimed the SDC carried "matching false paths and MAC multicycle exceptions." That
was wrong — they matched nothing — and has been corrected. The manual `buf_4`/`buf_16`
instances remain deliberate; nothing protecting them was lost.

**Clock period: 30 ns, in both files.** Chosen on evidence. canonical_v2 closed at 30 ns
(worst setup +4.909 ns, worst hold +0.093 ns at `max_ss_100C_1v60`, from
`55-openroad-stapostpnr/max_ss_100C_1v60/{max,min}.rpt`, 1000 paths each — note `metrics.csv`
reads `timing__setup__wns = 0.0` because WNS is clamped at zero when nothing violates). 32 ns
was rejected as unproven: `sweep_32ns` never finished, has no `final/metrics.json`, and its log
stops mid detailed-route at "70% with 9060 violations". The 32 in both files was uncommitted
residue from `run_sweep.sh`'s `sed`, not a considered setting.

**Carry this caveat:** `baseline_v3b`, also 30 ns and also v1, reports setup WNS −0.535 /
hold WNS −0.160. It differs from canonical_v2 by using honest macro views (`a2b9443`). 30 ns
closes on canonical_v2's macro views and does *not* close on baseline_v3b's. Never quote a
closure claim without naming the run.

#### D-008 continued — 2026-08-12 — post-fix 500-image regression: 497/500, unchanged

**The `fc_layer` fix is bit-exactness only. It has no accuracy impact.**

    RESULT: 497/500 correct
    Mismatches: [(340, 5, 3), (449, 3, 5), (460, 5, 9)]

Identical to the pre-fix figure in D-003 — same count, same three images, same
wrong digit on each: 340 (true 5, pred 3), 449 (true 3, pred 5), 460 (true 5, pred 9).
D-003 called these "visually-adjacent digit confusions, consistent with expected
quantization noise at the 99.02% INT8 baseline, not a functional defect." That reading
now has stronger support: the FC datapath was *also* wrong when D-003 was measured, and
correcting it moved none of the three. They are quantization noise, not fallout from the
capture bug.

**Provenance.**
- RTL as compiled: `c74c612` (`rtl/` byte-identical; the `fc_layer` fix itself is `dabdae9`)
- Log: `docs/evidence/regression_500_postfix_2026-08-12.log` (sha256 `96f9df2584914513…`)
- 500 images, 12.3 h wall (`44323.79 s`), `tb/test_top`, `TESTCASE=test_real_mnist_images`
- The `bc8e8b9` SDC change postdates this run but cannot affect it — an SDC constrains
  PnR and STA, not simulation.

**`TESTS=1 PASS=0 FAIL=1` and exit 2 are the expected result, not a broken run.**
`test_real_mnist.py:128` asserts `correct == N_IMAGES`, so any figure below a perfect
500/500 fails the test. The number to read is the `RESULT:` line above it. This is the
0B problem in its inverted form: a test that cannot pass is as uninformative as one that
cannot fail, and 497/500 is currently reported by an assertion nobody expects to hold.

**What this does and does not license.**
- The 497/500 figure is numerically unchanged, so it is *still true* — but it must be
  re-sourced. `docs/SIGNOFF_MANIFEST.md` cites `/tmp/pool_fix_check.log`, a path outside
  the repo, from a pre-`dabdae9` run. Regenerate it against this log (item 0D).
- `docs/PROVENANCE.md`'s functional-verification section needs the same re-sourcing.
- Bit-exactness against the golden model (CONV1 0/5408, CONV2 0/1936, POOL2 0/400,
  FC1 0/32, FC2 0/10) is proven on **image 0 only**. 497/500 is an argmax result and,
  as this whole entry demonstrates, argmax is nearly blind to datapath error — it hid
  the `fc_layer` bug behind a 10,730-point margin. The two claims are not substitutes.

#### D-008 continued — 2026-08-12 — the third always-failing gate

`flow_guard.py --check-modules` was defined as "no two files in `rtl/` may define the same
module." **This repo can never satisfy that.** `weight_rom`, `feature_buffer` and
`image_buffer` each intentionally have two sources — a behavioural `.v` for simulation and a
same-named `_bb.v` blackbox for OpenLane macro hookup — and both files exist on disk
permanently. The gate returned exit 1 on every invocation ever made, regardless of the
design's state.

**That is the third gate found today that cannot report the state it exists to report:**

| Gate | Failure mode |
|---|---|
| `tb/test_pool` | could not build at all — pointed at deleted `rtl/pooling/max_pool.v` |
| `test_real_mnist.py:128` | asserts `correct == N_IMAGES`, so 497/500 can never pass |
| `flow_guard --check-modules` | duplicate-module rule unsatisfiable by design, always exit 1 |

Two of the three fail always, one passes always. Both are the same defect: a gate whose
output does not vary with the thing it measures. An alarm that always rings gets ignored,
and the day it means something nobody notices — which is exactly how a check that had been
"passing" for weeks turned out never to have run.

**Fixed.** The check now asks the question that actually matters — not *is this module
defined twice*, but *did the flow pick the right one*:

    PnR -> _bb.v blackbox   (behavioural memories once synthesised as ~900k
                             flip-flops: the golden_v1 defect)
    sim -> behavioural .v   (the blackbox simulates as empty memory)

Known dual-source pairs are declared in a `DUAL_SOURCE` table; a duplicate outside that
table, both members in the flow, neither member, or the wrong member all exit 1. A `--flow
{pnr,sim}` argument selects the expectation, defaulting to `pnr`.

**Shown to both pass and fail**, per the rule that a checker never demonstrated to fail is
not evidence:

- `--check-modules pnr/openlane/config.json` → **exit 0**,
  "3 dual-source pair(s) correctly resolved for flow=pnr"
- same config with `--flow sim` → **exit 1**, three `WRONG MEMBER` reports
- `VERILOG_FILES` temporarily repointed at `rtl/memory/feature_buffer.v` — i.e. the
  golden_v1 defect reproduced deliberately → **exit 1**:

      'feature_buffer': WRONG MEMBER in the pnr flow
          in flow : rtl/memory/feature_buffer.v
          expected: rtl/memory/feature_buffer_bb.v

  `preflight.py` caught the same injection independently ("behavioral feature_buffer.v in
  VERILOG_FILES"), which is the cross-check working as designed. Injection reverted;
  `config.json` verified clean against HEAD.

**Both gates then passed and `canonical_v3_postfix` was launched** — the first PnR run on
post-`dabdae9` RTL, and the run that unblocks 0D.

**Score for the two days: four broken checkers, two real defects.**

Checkers: ungated `conv1_monitor`; positional compare against a transposed golden;
a stale log; a post-hoc read of a ping-ponged bank.

Real defects: (1) three dead `rtl/mac/mac_unit_dbg.v` references left after the file
was deleted, which had silently killed both `cd tb/test_top && make` and
`make compile_top` — including D-005's stated reproduction path; (2) `fc_layer.v`'s
one-cycle-early capture, worth ~1 LSB on 4/32 FC1 neurons, present in both FC
layers and in the taped-out GDS.

**Defect (2) was initially misfiled as a fifth checker artifact** — see the Bug 5
retraction above. The measuring apparatus in this repo has been wrong more often
than the RTL, but not always, and the cost of assuming otherwise is that the one
true signal gets filed as noise.
