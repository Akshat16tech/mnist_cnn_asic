> History file: numbers belong to the run or date they name and are not current. Current signoff: p63_19ns_eco at 19 ns (docs/evidence/signoff_audit_2026-10-13).

> Historical debug log, kept because other files cite its numbered entries (D-nnn). Each entry describes the design at the time it was written. Current results are in docs/RESULTS.md and the test setup in docs/VERIFICATION.md; where they disagree, those files win.

---

### D-003: CLOSED, 497/500 (99.4%) on corrected RTL
Final regression: `/tmp/pool_fix_check.log`, cocotb's own assertion output.
3 mismatches: image 340 (true 5, pred 3), 449 (true 3, pred 5), 460 (true 5, pred 9).
All visually-adjacent digit confusions, consistent with expected quantization
noise at 99.02% INT8 baseline [re-measured: 99.03% on the current weights, see DECISIONS.md REF-05], not a functional defect.

### D-005: CLOSED, 98/98 deleted, 497/500 is now real and sourced
`docs/PROVENANCE.md` updated. Number traces to the log above, reproducible
via `cd tb/test_top && make`.

### D-007: canonical_v2 replaces both historical runs
Fresh PnR on commit `91ba5b2` (BUG-004-fixed RTL; BUG-004 is the max-pool path error that commit 91ba5b2 corrected) + committed config
(`86767a7`). Result: setup WNS +4.909 ns, hold WNS +0.0918 ns, antenna 1/1,
82,636 instances, 1.75 mm² die -- matches `antenna_fix_attempt`'s PPA
almost exactly. The pooling correctness fix cost nothing in PPA.
LVS/Magic DRC/KLayout DRC/route DRC all 0. This is the first canonical
run this project has had.

### D-008: 2026-08-11, CLOSED, the "POOL1 mismatch" was three measurement bugs, not an RTL defect
No RTL was changed. Nothing was found wrong with the hardware. What follows is
the record of how an apparent POOL1 defect dissolved under inspection, including
one wrong inference of mine that was asserted before it was checked.

**The starting claim.** `logs/sim_pool1.log` reports, for image 0:
`POOL1 rtl_count=1752 golden_count=1352`, `mismatches=617`, first five all
`(i, rtl=2, golden=10)`. This was cited as live evidence of a POOL1 fault.

**Wrong inference, now retracted.** I observed 1752 - 1352 = 400, noted that 400
is exactly `pool_total` for POOL2 (`mnist_cnn_top.v:350-357`), and concluded that
POOL1 was emitting 400 more activations than expected: "a sequencing/addressing
symptom, not a value-arithmetic one." That was written into `repo-notes.md` as a
finding. **It is wrong.** I had the coincidence in hand and drew the causal arrow
outward at the RTL without first checking the instrument that produced the number.
The correct reading was available at the time and I did not look.

**Bug 1: the collector is not gated to POOL1.** `sim_top/test_top.py:172-181`
(`conv1_monitor`, which fills `pool1_vals`) gates on exactly one condition:

    if int(dut.pool_wr_en_r.value) == 1:

There is no `fsm_state` term. `pool_wr_en_r` comes from `pool_wr_en_reg` in the
single inline pooling always-block at `mnist_cnn_top.v:359-402`, which serves both
pooling passes: only `pool_total` changes between them. The list therefore holds
POOL1's 1352 writebacks followed by POOL2's 400. **1752 = 1352 + 400 by
construction.** The count gap was the checker, and the "400 extra activations"
reading was an artifact of my own making.

**Bug 2: the value comparison is positional against a transposed golden.**
`test_top.py:321` does `got = pool1_vals[:len(gold)]` and compares by index. POOL1
completes before POOL2 begins, so the truncation does isolate POOL1 samples and the
617 is not POOL2 contamination, but the comparison is arrival-order versus a
channel-major golden file, while the RTL writes pixel-major/channel-minor
(`addr = pixel*8 + ch`). `pool_monitor`'s own docstring (`test_top.py:151-159`)
already records this exact pattern producing "98 mismatches, unchanged across three
separate RTL edits." The address-keyed `pool_monitor` exists as its replacement.
The `ADDR-MAPPED` and `SORTED` diagnostics that would have settled it (lines
328-372) appear nowhere in the log.

**Bug 3: the log predates every relevant fix.** Decisive, and it makes bugs 1 and
2 moot. Every one of the 10 images in that run predicts 5: images labelled
7, 2, 1, 0, 4, 9, 6, 3, 8 included, and only image 6 "passes", because its label
happens to be 5. That is the AXI-handshake signature of `eb7460a` / `f075bc5` /
`bf06978`. The run also predates the stale-`weights_all.hex` fix (`e78f847`) and
the `feature_buffer` 4096→8192 fix (`8e107cd`). Same image, same testbench,
same cycle count, opposite result:

| Source | Image 0 | Cycles |
|---|---|---|
| `logs/sim_pool1.log` | label=7 predicted=5 FAIL | 328,650 |
| `docs/rtl_accuracy_10of10.json` | label=7 predicted=7 PASS | 328,650 |

The POOL1 numbers describe a chip being fed an image that never arrived.

**Status.** There is no demonstrated live POOL1 mismatch. The conv bias path had
already been eliminated as a cause by earlier work and stays eliminated, but note
that the thing it was competing to explain does not currently exist as a
reproducible defect.

**Collateral: mtime is not provenance here.** `sim_pool1.log` is stamped
2026-08-10 22:10, three minutes *after* `8e107cd`, yet holds pre-fix content,
much of `logs/` shares that exact timestamp from a bulk restamp. Date a log by its
content, not its mtime.

**Contrast: `docs/evidence/mismatch_extract.txt` passes the same audit.** Checked
with the identical method and it holds up. CONV1 `0/5408` bit-exact against a
golden recomputed live from `dut.u_weight_rom.rom` / `dut.u_bias_rom.mem`, which is
impossible under `bf06978` or `e78f847`; its monitor at
`tb/test_top/test_single_image_trace.py:268-273` is both state-gated
(`if state == ST_CONV1`) and address-keyed, so neither Bug 1 nor Bug 2 applies; and
it lacks the `POOL1 HW-vs-GOLDEN` line added by the current uncommitted working-tree
edit, bounding it to at-or-after `8e107cd`. The every-image-predicts-5 test is
structurally inapplicable to it: `TESTS=1`, one image, zero `predicted=` lines.
**CONV1 0/5408 is citable.** Its companion figure `CONV2 421/1936` is real but
*unattributed*: line 652 builds the CONV2 golden from `golden_pool1`, the software
pooling result rather than the hardware's, so an upstream POOL1 divergence would be
inherited and counted as a CONV2 fault. The uncommitted diff adds the
`POOL1 HW-vs-GOLDEN: N/1352` check that separates the two; it has not been run.
*(Superseded 2026-08-12, see continuation below: it was run, CONV2 is now 0/1936,
and the POOL1 check turned out to be broken in a fourth way.)*

**Lesson.** Two of the three bugs were in the measuring apparatus and the third was
in the age of the data. Before treating a golden-model disagreement as an RTL
defect: confirm the probe is gated to the state you think it is, confirm the
comparison ordering matches the RTL's own address convention, and confirm the run
postdates the fixes you already made.

---

#### D-008 continued: 2026-08-12, the check was run; full stage sweep

**Build breakage found first.** `tb/test_top` could not build at all:

    No rule to make target '.../rtl/mac/mac_unit_dbg.v', needed by 'sim_build/Vtop.mk'

`rtl/mac/mac_unit_dbg.v` was deleted from the tree and from git tracking (last
present at `91ba5b2`) but three build files still named it: root `Makefile` lines
24 and 41, and `tb/test_top/Makefile:9`. So both `cd tb/test_top && make` and
`make compile_top` were dead, including the exact reproduction recipe D-005 cites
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

**The new POOL1 check is itself broken: bug 4, same family.** It reads
`dut.u_feat_buf.bank1[a]` *after the whole inference finishes*. The banks
ping-pong: POOL1 fills bank1[0..1351], CONV2 writes bank0, then POOL2's `SUB_START`
(`fsm_controller.v:428-429`) sets `act_wr_bank<=1; act_wr_addr<=0` while
`pool_wr_addr_reg` resets to 0 (`mnist_cnn_top.v:373-377`), so **POOL2 overwrites
bank1[0..399]**. The check inspects the pong. 308 < 400 (the other ~92 coincide,
mostly zeros) and all printed mismatches fall in `a=0..20`. Decisive corroboration
in the same run: CONV2 `0/1936` is computed from `golden_pool1` and read by hardware
out of that same bank1: if POOL1 had written 308 wrong values, CONV2 could not have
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
divergence is in accumulation. Note −96/−126/−144 are far under one LSB of `>>23`;
those neurons flipped only because golden sat just above an integer boundary,
which implies the accumulator is slightly low on many neurons and only four crossed
a rounding edge. FC1's capture is sound (`test_single_image_trace.py:261`, live off
the write bus, state-gated `ST_FC1`, address-keyed), so this survives the failure
modes above. Magnitude is negligible end-to-end: this run predicts 7 on label 7
with scores `[-6544,-3855,-92,103,-7293,-5090,-14016,10934,-5044,204]`: a 10,730
margin. Consistent with 497/500.

**~~Bug 5: the FC1 tap trace is one cycle out of phase.~~ RETRACTED 2026-08-12.**
I logged `Total real tap mismatches: 397` as a monitor defect: "a one-cycle lag
consistent with `weight_rom`'s registered read", not a datapath fault. **That
attribution was backwards.** The monitor is faithful. `rtl_w[i] == gold_w[i-1]`
because *the RTL itself* is shifted by one, which is the real defect and is
described below. The only part of that paragraph that held is that the unshifted
compare cannot localise the 879. After five genuine measurement artifacts in two
days I had formed a habit of reaching for "the checker is wrong" first, and applied
it to the one trace that was telling the truth.

**FC1 root cause: localised exactly, `fc_layer.v`.** Re-running the deep trace with
the comparison phase-corrected (trace entry 0 treated as a stale bus sample, entry
`k` compared against golden tap `k-1`):

    SPURIOUS TAP 0 (stale bus, not a real tap): req_cnt=2 w=-87 a=9 product=-783
    PHASE-CORRECTED total tap mismatches: 0
    Highest golden tap index captured: 398; NEVER captured: [399]
    DROPPED TAP 399: w=16 a=6 product=96
    LOCALISATION: golden=30016 + stale(-783) - dropped(96)
                = predicted_rtl 29137   actual_rtl 29137   EXACT MATCH

**879 = 783 + 96.** All 399 comparable taps match golden exactly: multiplier,
weights, activations and addressing are all correct. The defect is one spurious
product at the head and one real product dropped at the tail:

- `fc_layer.v:135` documents "captures the data for index (req_cnt-2) … once
  req_cnt>=2", but `fc_layer.v:151` reads `if (req_cnt >= 11'd1)`. `weight_rom` is
  registered and `rom_data_d1` adds a second stage, so index 0's weight only
  reaches `rom_data_d1` at `req_cnt==2`. Capturing at 1 latches stale bus data and
  pulses `mac_valid`, accumulating a junk product.
- Termination at `fc_layer.v:157` is `req_cnt == input_len`, so the last capture is
  at `req_cnt==400` = tap **398**. Tap 399 is never captured.

Fixing needs both halves: capture at `>= 11'd2` *and* run to `input_len + 1`,
since changing only the first would drop tap 0 as well.

**`fc_layer` is shared, so FC2 carries the same defect** at `input_len=32`. This
revises the cascade claim above: the ≤508 bound still holds and cascade is still
part of FC2's `10/10`, but FC2 also has its own stale-plus-dropped error, and the
two cannot be separated without tracing FC2's taps the same way.

**Every accuracy figure for this design was measured with this bug present**,
497/500, the 10/10, and the `baseline_v3b` GDS. Any fix invalidates that regression
baseline until it is re-run.

#### D-008 continued: 2026-08-12, 0H: `tb/test_pool` retargeted, and shown to fail

The design had **zero pooling tests**. `tb/test_pool/Makefile:2` pointed at
`rtl/pooling/max_pool.v`, deleted after being confirmed dead, leaving `rtl/pooling/`
an empty directory, so the testbench could not even build. That gap is what let the
POOL1 confusion above run for two days.

Retargeted at the live inline path (`mp_acc_r` / `mp_feed_cnt` / `pool_out_captured_r` /
`pool_wr_en_r` in `mnist_cnn_top.v`). The logic is not a module, so the tests elaborate
the full top and monitor the pooling **write bus**. Expected values are computed from
the conv values *the RTL itself wrote*, not from a software conv model, so a conv bug
can neither fail nor pass these tests: they test pooling only. All four failure modes
catalogued above are avoided by construction: writes bucketed by `fsm_state` and
separated by `pool_wr_en_r`; every comparison keyed by the RTL's own `pool_wr_addr_r`;
values captured on the write bus at the cycle written, never read back out of
`feature_buffer` after POOL2 has overwritten `bank1[0..399]`.

Clean run: **`TESTS=5 PASS=5 FAIL=0`**, capture `conv1=5408 conv2=1936 pool_writes=1752`.

**Fault injection: the tests were shown to fail.** A checker never demonstrated to
fail is not evidence. `mnist_cnn_top.v:382` was temporarily changed to
`2'd2: mp_acc_r <= mp_acc_r;`, dropping sample 2 of every 4-sample window, and the
suite rerun:

| Test | Result | Assertion |
|---|---|---|
| `test_pool_write_counts_and_addresses` | PASS | none (count/addressing unaffected by the fault) |
| **`test_pool1_reduces_conv1_correctly`** | **FAIL** | `assert not bad` → `POOL1: 61/1352 windows wrong` |
| **`test_pool2_reduces_conv2_correctly`** | **FAIL** | `assert not bad` → `POOL2: 38/400 windows wrong` |
| `test_stimulus_exercises_all_four_positions` | PASS | none (property of the image, not the RTL) |
| `test_pool_outputs_within_relu_clip_range` | PASS | none (dropped sample cannot leave `[0,127]`) |

`TESTS=5 PASS=3 FAIL=2`. First mismatches POOL1 `(addr, expected, rtl)`
`[(30,60,45), (31,27,17), (49,76,49), (54,4,0), (72,10,0)]`; POOL2
`[(1,4,0), (7,12,9), (9,22,0), (34,5,0), (68,7,0)]`: RTL strictly below expected in
every case, the correct signature for a dropped sample in a max reduction. Three tests
passing is the point: the suite discriminates rather than failing loudly on everything.

**The fault corrupted only 61 of 1352 POOL1 windows: 4.5%.** A defect that narrow is
invisible to argmax, which is exactly why this test had to exist. The injection was
reverted and `rtl/` verified clean against `c50c5ee` before committing; the faulted
`sim_build` was cleared so no stale binary can reproduce those failures.

**Stimulus adequacy is asserted, not assumed.** POOL1 window-max position histogram for
image 0 is `{0: 1130, 1: 63, 2: 71, 3: 88}`. Position 0 dominates because MNIST borders
are flat and ties resolve to the first index, but 222 windows take their maximum from
positions 1-3. Had the image been degenerate, the two reduction tests could have passed
against an accumulator wired to a single sample: the precise defect the deleted
`max_pool.v` had, with `acc_in_1..3` hardwired to 0.

#### D-008 continued: 2026-08-12, 0E: one SDC, and three exceptions that never applied

There were two constraint files. `config.json` pointed at `syn/constraints.sdc` (v1 content);
the audited, corrected `syn/constraints_v2.sdc` was referenced by **nothing** and had never
been used by any run. Two SDCs with different clock periods, one of them dead, is a provenance
defect in its own right. v2's content is now merged into `constraints.sdc` and v2 is retired,
one SDC, recoverable from history.

**The three exceptions removed were inert, and this was proven rather than assumed.**
`canonical_v2` ran with v1, all three present. Its own `warning.log`:

    [STA-0361] net 'u_rst_sync/sync_ff[0]' not found.       x78
    [STA-0471] no valid objects specified for -from.       x156
    [STA-0473] no valid objects specified for -to.         x156
    [STA-0472] no valid objects specified for -through      x78

- `set_false_path -through [get_nets {u_rst_sync/sync_ff[0]}]`: the hierarchical name does not
  survive `SYNTH_HIERARCHY_MODE: flatten`. The port-based `set_false_path -from [get_ports rst]`
  was already present alongside it in v1 and is what actually covers the reset tree; it is kept.
- `set_multicycle_path 4 -setup` / `3 -hold`, `s1_weight` → `s3_acc`: no such path exists.
  `mac_unit.v` has two register stages: `s1_weight` (:32) → `s2_product <= s1_weight*s1_act`
  (:34) → `s3_acc <= s3_acc + s2_product` (:38). Nothing both starts at `s1_weight` and ends at
  `s3_acc`, hence 156 `-from` and 156 `-to` "no valid objects" warnings.

So **canonical_v2's +4.909 ns worst setup slack was measured with these exceptions present but
contributing nothing.** Removing them cannot move timing. The only substantive change in the
merged file is `set_driving_cell` on all inputs, which makes input paths *harder*.

`repo-notes.md` claimed the SDC carried "matching false paths and MAC multicycle exceptions." That
was wrong (they matched nothing) and has been corrected. The manual `buf_4`/`buf_16`
instances remain deliberate; nothing protecting them was lost.

**Clock period: 30 ns, in both files.** Chosen on evidence. canonical_v2 closed at 30 ns
(worst setup +4.909 ns, worst hold +0.093 ns at `max_ss_100C_1v60`, from
`55-openroad-stapostpnr/max_ss_100C_1v60/{max,min}.rpt`, 1000 paths each, note `metrics.csv`
reads `timing__setup__wns = 0.0` because WNS is clamped at zero when nothing violates). 32 ns
was rejected as unproven: `sweep_32ns` never finished, has no `final/metrics.json`, and its log
stops mid detailed-route at "70% with 9060 violations". The 32 in both files was uncommitted
residue from `run_sweep.sh`'s `sed`, not a considered setting.

**Carry this caveat:** `baseline_v3b`, also 30 ns and also v1, reports setup WNS −0.535 /
hold WNS −0.160. It differs from canonical_v2 by using real macro views (`378a5d4`). 30 ns
closes on canonical_v2's macro views and does *not* close on baseline_v3b's. Never quote a
closure claim without naming the run.

#### D-008 continued: 2026-08-12, post-fix 500-image regression: 497/500, unchanged

**The `fc_layer` fix is bit-exactness only. It has no accuracy impact.**

    RESULT: 497/500 correct
    Mismatches: [(340, 5, 3), (449, 3, 5), (460, 5, 9)]

Identical to the pre-fix figure in D-003, same count, same three images, same
wrong digit on each: 340 (true 5, pred 3), 449 (true 3, pred 5), 460 (true 5, pred 9).
D-003 called these "visually-adjacent digit confusions, consistent with expected
quantization noise at the 99.02% INT8 baseline [re-measured: 99.03% on the current weights, see DECISIONS.md REF-05], not a functional defect." That reading
now has stronger support: the FC datapath was *also* wrong when D-003 was measured, and
correcting it moved none of the three. They are quantization noise, not fallout from the
capture bug.

**Provenance.**
- RTL as compiled: `c50c5ee` (`rtl/` byte-identical; the `fc_layer` fix itself is `d164941`)
- Log: `docs/evidence/regression_500_postfix_2026-08-12.log` (sha256 `96f9df2584914513…`)
- 500 images, 12.3 h wall (`44323.79 s`), `tb/test_top`, `TESTCASE=test_real_mnist_images`
- The `3e42e4f` SDC change postdates this run but cannot affect it: an SDC constrains
  PnR and STA, not simulation.

**`TESTS=1 PASS=0 FAIL=1` and exit 2 are the expected result, not a broken run.**
`test_real_mnist.py:128` asserts `correct == N_IMAGES`, so any figure below a perfect
500/500 fails the test. The number to read is the `RESULT:` line above it. This is the
0B problem in its inverted form: a test that cannot pass is as uninformative as one that
cannot fail, and 497/500 is currently reported by an assertion nobody expects to hold.

**What this does and does not license.**
- The 497/500 figure is numerically unchanged, so it is *still true*, but it must be
  re-sourced. `docs/SIGNOFF_MANIFEST.md` cites `/tmp/pool_fix_check.log`, a path outside
  the repo, from a pre-`d164941` run. Regenerate it against this log (item 0D).
- `docs/PROVENANCE.md`'s functional-verification section needs the same re-sourcing.
- Bit-exactness against the golden model (CONV1 0/5408, CONV2 0/1936, POOL2 0/400,
  FC1 0/32, FC2 0/10) is proven on **image 0 only**. 497/500 is an argmax result and,
  as this whole entry demonstrates, argmax is nearly blind to datapath error: it hid
  the `fc_layer` bug behind a 10,730-point margin. The two claims are not substitutes.

#### D-008 continued: 2026-08-12, the third always-failing gate

`flow_guard.py --check-modules` was defined as "no two files in `rtl/` may define the same
module." **This repo can never satisfy that.** `weight_rom`, `feature_buffer` and
`image_buffer` each intentionally have two sources: a behavioural `.v` for simulation and a
same-named `_bb.v` blackbox for OpenLane macro hookup, and both files exist on disk
permanently. The gate returned exit 1 on every invocation ever made, regardless of the
design's state.

**That is the third gate found today that cannot report the state it exists to report:**

| Gate | Failure mode |
|---|---|
| `tb/test_pool` | could not build at all: pointed at deleted `rtl/pooling/max_pool.v` |
| `test_real_mnist.py:128` | asserts `correct == N_IMAGES`, so 497/500 can never pass |
| `flow_guard --check-modules` | duplicate-module rule unsatisfiable by design, always exit 1 |

Two of the three fail always, one passes always. Both are the same defect: a gate whose
output does not vary with the thing it measures. An alarm that always rings gets ignored,
and the day it means something nobody notices, which is exactly how a check that had been
"passing" for weeks turned out never to have run.

**Fixed.** The check now asks the question that actually matters, not *is this module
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
- `VERILOG_FILES` temporarily repointed at `rtl/memory/feature_buffer.v`: i.e. the
  golden_v1 defect reproduced deliberately → **exit 1**:

      'feature_buffer': WRONG MEMBER in the pnr flow
          in flow : rtl/memory/feature_buffer.v
          expected: rtl/memory/feature_buffer_bb.v

  `preflight.py` caught the same injection independently ("behavioral feature_buffer.v in
  VERILOG_FILES"), which is the cross-check working as designed. Injection reverted;
  `config.json` verified clean against HEAD.

**Both gates then passed and `canonical_v3_postfix` was launched**: the first PnR run on
post-`d164941` RTL, and the run that unblocks 0D.

**Score for the two days: four broken checkers, two real defects.**

Checkers: ungated `conv1_monitor`; positional compare against a transposed golden;
a stale log; a post-hoc read of a ping-ponged bank.

Real defects: (1) three dead `rtl/mac/mac_unit_dbg.v` references left after the file
was deleted, which had silently killed both `cd tb/test_top && make` and
`make compile_top`, including D-005's stated reproduction path; (2) `fc_layer.v`'s
one-cycle-early capture, worth ~1 LSB on 4/32 FC1 neurons, present in both FC
layers and in the taped-out GDS.

**Defect (2) was initially misfiled as a fifth checker artifact**, see the Bug 5
retraction above. The measuring apparatus in this repo has been wrong more often
than the RTL, but not always, and the cost of assuming otherwise is that the one
true signal gets filed as noise.

### D-009: 2026-08-12, CLOSED (answered in D-012), `canonical_v3_postfix` differs from `canonical_v2` by a rigid +90 nm origin shift, and by eleven other config keys nobody intended to change

Two separate findings. The first explains the GDS diff and is closed. The second is
worse than the first and is why this entry stayed open until D-012.

**Finding 1: the layer XOR is a rigid translation, not a layout change.**

Comparing `canonical_v2` against `canonical_v3_postfix` layer-by-layer, every layer
XORs to **exactly zero** once `canonical_v3_postfix` is shifted uniformly by **+90 nm
in X**. Not "nearly zero", not "zero except on metal": zero, on every layer, under
one single global translation. A design whose placement, routing, or synthesis had
actually changed cannot produce that: a rigid whole-layout translation with no
residual is a coordinate-frame difference, not a physical difference.

*Root cause.* `MAGIC_ZEROIZE_ORIGIN: true` has been set in `config.json` continuously
since the initial commit `3c47263` (present at HEAD, line 62). Under `canonical_v2`'s
`FP_SIZING: "relative"` the die origin was already at zero, so zeroizing was a no-op
and the key had no observable effect for the entire life of the project. `config.json`
now sets `FP_SIZING: "absolute"` with `DIE_AREA: "0 0 1500 1500"` and
`CORE_AREA: "10 10 1490 1490"` (lines 83-85). Under absolute sizing the origin is no
longer implicitly zero, so the same long-standing key became a **real** translation for
the first time. The key did not change; the thing it operates on did.

*Confidence: high.* Falsifier: if this were a genuine layout difference, the XOR
residual would be non-zero on at least one layer under every candidate translation.
A single global shift zeroing all layers simultaneously is not something a placement
or routing delta can fake.

*Consequence.* The fix is one key (`MAGIC_ZEROIZE_ORIGIN: false`) and it is the only
change made before the re-run launched under this entry. **This finding does not, by
itself, invalidate `canonical_v3_postfix`'s timing or DRC results**, since a rigid
translation does not change them. It is Finding 2 that does.

**Finding 2: the config drifted on eleven further keys, and the three suspect ones
turned out to be legitimate.**

The prior suspicion was that `canonical_v2` had run with `FP_PPL_MODE`,
`CTS_SINK_CLUSTERING_SIZE` and `RUN_POST_GRT_RESIZER_TIMING` values that exist in no
commit: i.e. that `canonical_v2` was unreproducible. **That suspicion is wrong, and is
retracted.** All three trace to committed configs; two arrived through OpenLane's
deprecated-alias mechanism, which is why a literal grep for the modern names missed them:

| resolved key (v2) | value | how it got there | committed as |
|---|---|---|---|
| `FP_PPL_MODE` | `random_equidistant` | deprecated alias | `"FP_IO_MODE": 1` |
| `RUN_POST_GRT_RESIZER_TIMING` | `true` | deprecated alias | `"GLB_RESIZER_TIMING_OPTIMIZATIONS": true` |
| `CTS_SINK_CLUSTERING_SIZE` | `16` | set verbatim | `"CTS_SINK_CLUSTERING_SIZE": 16` |

The alias table is in the installed OpenLane, not in this repo:
`openlane/steps/openroad.py:1028` declares `FP_PPL_MODE` with
`deprecated_names=[("FP_IO_MODE", _migrate_ppl_mode)]`, the migration mapping int
`0 → "matching"`, `1 → "random_equidistant"`; `openlane/flows/classic.py:162` declares
`RUN_POST_GRT_RESIZER_TIMING` with `deprecated_names=["GLB_RESIZER_TIMING_OPTIMIZATIONS"]`.
Both migrations reproduce `canonical_v2/resolved.json` exactly.

Scanning every revision of `pnr/openlane/config.json` in order, all three keys were
present from `3c47263` (2026-06-10) through `86767a7` (2026-08-02), and `86767a7` is
the config D-007 names as the one `canonical_v2` was run from. `100db97` then dropped
`FP_IO_MODE` and `GLB_RESIZER_TIMING_OPTIMIZATIONS`; `693bf8a` dropped
`CTS_SINK_CLUSTERING_SIZE`. Both commits are 2026-08-05 remediation-era cleanups.
`canonical_v2` is reproducible from a committed config. Its provenance stands.

*The real problem.* Diffing `canonical_v2/resolved.json` against
`canonical_v3_postfix/resolved.json` gives 16 differing keys, 12 after excluding paths:

| key | canonical_v2 | canonical_v3_postfix |
|---|---|---|
| `FP_SIZING` | `relative` | `absolute` |
| `DIE_AREA` | *(none)* | `0 0 1500 1500` |
| `CORE_AREA` | *(none)* | `10 10 1490 1490` |
| `FP_CORE_UTIL` | `30` | `40` |
| `PL_TARGET_DENSITY_PCT` | `62` | `45` |
| `SYNTH_STRATEGY` | `DELAY 3` | `AREA 0` |
| `FP_PPL_MODE` | `random_equidistant` | `matching` |
| `CTS_SINK_CLUSTERING_SIZE` | `16` | `25` |
| `RUN_POST_GRT_RESIZER_TIMING` | `true` | `false` |
| `DRT_OPT_ITERS` | `64` | `20` |
| `DESIGN_REPAIR_REMOVE_BUFFERS` | `true` | `false` |
| `MACRO_PLACEMENT_CFG` | `macro_placement.cfg` | `macro_placement_v2.cfg` |

Only two of these were deliberate: `DESIGN_REPAIR_REMOVE_BUFFERS: false` is the
documented `5fad772` fix protecting the manual fanout buffers, and
`macro_placement_v2.cfg` accompanies the real macro views. The other ten are
**silent reversions to OpenLane defaults**, caused by deleting keys from `config.json`
during the 2026-08-05 cleanups without recording that deletion changes behaviour. A
deleted key is not a neutral act; it hands the value to whatever the tool's default is.
`SYNTH_STRATEGY` moving from `DELAY 3` to `AREA 0` and `FP_CORE_UTIL` from 30 to 40 are
not cosmetic: they change the netlist and the floorplan.

*Therefore:* `canonical_v3_postfix` is **not** a controlled comparison against
`canonical_v2`. It confounds the `d164941` `fc_layer` fix with ten unintended config
changes, so **no PPA or timing delta between the two runs is attributable to the RTL
fix**, and none should be quoted as such. This supersedes any such comparison made
before today.

*Confidence: high*: the table is a direct key-by-key diff of the two runs' own
`resolved.json` files, which are OpenLane's post-resolution record, not our
reconstruction.

**What is NOT yet established:** whether restoring the ten drifted keys reproduces
`canonical_v2`'s +4.909 ns setup WNS on the current macro views. That is a separate
run and has not been done. The re-run launched under this entry changes
**`MAGIC_ZEROIZE_ORIGIN` only**: it isolates Finding 1 and deliberately leaves the
Finding 2 drift in place, so that the origin shift can be confirmed gone without a
second variable moving at the same time. Restoring the drifted keys is the next run,
not this one.

**RESULT: `canonical_v3_zerofix`, completed 2026-08-12, exit 0.** Finding 1 is
**confirmed and closed**. `MAGIC_ZEROIZE_ORIGIN: false` took the KLayout XOR from
**13,534,842 to 0** (`runs/canonical_v3_zerofix/final/metrics.csv:282`,
`design__xor_difference__count,0`). The flow ran to completion through the XOR and
checker steps. The +90 nm translation is gone and the layout now matches
`canonical_v2` exactly, which is the direct confirmation that the difference was a
coordinate frame and never a physical change.

**Finding 2 is now measured, and it is worse than "unintended".** The post-PnR STA
summaries of `canonical_v3_zerofix` and `canonical_v3_postfix` are **byte-identical**
(`diff` of the two `*stapostpnr*/summary.rpt` reports no differences). That is the
expected result: `MAGIC_ZEROIZE_ORIGIN` is a Magic GDS-write option and cannot affect
timing, and it makes the pair a clean control. Against `canonical_v2`:

| metric (worst corner `max_ss_100C_1v60`) | canonical_v2 | v3_postfix **and** v3_zerofix |
|---|---|---|
| Setup WNS | **+4.9087 ns** | **+1.7572 ns** |
| Hold WNS | **+0.0918 ns** | **−0.3782 ns** |
| Hold violation count | **0** | **63** (21 × 3 ss corners) |
| Hold TNS | 0.0000 | **−6.0572** |
| Max slew violations | 1188 | 934 |
| Max cap violations | 2 | 0 |

So the ten silently-reverted keys cost roughly **3.15 ns of setup margin and broke hold
outright** in all three `ss` corners. None of the 63 hold violations are reg-to-reg
("of which reg to reg" = 0). This is no longer a provenance nit: the current committed
config does not produce a signoff-clean run, and `canonical_v2` remains the only
hold-clean result this project has.

*This does not change the Finding 1 conclusion*, and it is not caused by the
`MAGIC_ZEROIZE_ORIGIN` edit: the byte-identical summaries prove that edit is timing
neutral. It raises the priority of restoring the drifted keys, which remains the next
run and is still **not done**.

### D-010: 2026-08-12, CLOSED (fixes and the remaining warnings in docs/evidence/lint_fix_2026-10-15), the 455 lint warnings are 441 generated-file noise and 14 real ones; two have physical consequences

**Nothing was fixed under this entry.** This is a measurement record only. `bias_rom`
in particular is a Phase 1 item and is to be **measured before it is changed**, see
the note at the end.

Source: `pnr/openlane/runs/canonical_v3_postfix/01-verilator-lint/verilator-lint.log`
(Verilator 5.048), the lint step of the run described in D-009.

**441 of 455 are not ours.** Every `TIMESCALEMOD` warning points at a single
OpenLane-generated blackbox stub in the run's own scratch dir,
`runs/canonical_v3_postfix/tmp/91aa61dddcc44b588ba4a47594eb72ad.bb.v`: one warning
per module inside it. Not one originates in `rtl/`. The filename is a content hash and
changes from run tag to run tag, so this count is not a stable metric and should not be
tracked as one.

*Related:* `config.json` sets `VERILATOR_LINT_ARGS`, which OpenLane reports as **"an
unknown key ... provided"** and ignores (visible in the D-009 re-run's startup log).
Whatever suppression that key was meant to apply has never been in effect, which is the
likely reason this generated-file noise has never been filtered.

**The 14 real findings**, all `UNUSEDSIGNAL`, in three hand-written files. Note that
lint runs on the *PnR* file list, so the blackboxed memories (`weight_rom`,
`feature_buffer`, `image_buffer`) contribute nothing here, their internals are not
being linted at all.

| # | Site | Signal | Class |
|---|---|---|---|
| 1 | `rtl/memory/bias_rom.v:3` | `clk` | **physical** |
| 2 | `rtl/memory/bias_rom.v:4` | `addr[7]` | dead address bit |
| 3-6 | `rtl/conv/conv_engine.v:84` | `v0`,`v1`,`v2`,`v3` | **physical / design-intent** |
| 7-10 | `rtl/conv/conv_engine.v:123-126` | `wbank_{0..3}_idx_full[5:4]` | informational |
| 11 | `rtl/control/fsm_controller.v:183` | `scaled_full[63:32]` | informational |
| 12 | `rtl/control/fsm_controller.v:211` | `pool_base[15:13]` | informational |
| 13 | `rtl/control/fsm_controller.v:215` | `pool_quad_off[15:13]` | informational |
| 14 | `rtl/control/fsm_controller.v:223` | `pool_all_done` | dead logic |

**Finding A: `bias_rom` is the only memory that synthesizes into standard cells, and
its read is asynchronous.**

`bias_rom.v` declares a `clk` port and never references it; the read is combinational.
It is also the **only** memory in the design without a `_bb.v` blackbox: `rtl/memory/`
holds `_bb.v` stubs for `feature_buffer`, `image_buffer` and `weight_rom`, and the
`DUAL_SOURCE` table in `flow_guard.py` covers exactly those three. `config.json:12`
puts the behavioral `bias_rom.v` directly into `VERILOG_FILES`. Consequence: 66 × 32 =
2112 bits of `$readmemh` constant ROM are synthesized into real combinational logic on
every PnR run, on an unclocked read path, and this has been true of every run this
project has ever done including the taped-out one. `addr[7]` is dead for the same
reason the array is small: `mem` is `[0:65]`, so the top address bit can never assert.

*This is a measurement target, not a bug report.* The area and timing contribution of
that 2112-bit combinational ROM has never been isolated. It must be measured on a real
run before anyone changes the module: converting it to a clocked read or blackboxing
it would move both the area number and the bias-preload timing that
`mnist_cnn_top.v`'s 5-state `bload_state` machine depends on, and doing that blind
would destroy the baseline it should be compared against.

**Finding B: the conv MAC array's valid handshake is wired up and then discarded.**

`conv_engine.v:84` declares `wire v0, v1, v2, v3`. These are not stray declarations:
lines 139-140 connect them to the MAC array's `valid_0..valid_3` outputs, and nothing
in the file ever reads them. The engine therefore ignores the MACs' own completion
signalling and sequences entirely on fixed-latency counting via `pre_cnt`.

That is correct **only** while MAC latency remains exactly what the counters assume.
It is the same hazard class as the registered-`weight_rom`/`PRELOAD` coupling repo-notes.md
already flags: a silent timing contract between two modules, enforced by nothing, with
the signal that *would* enforce it present in the netlist and unread. Synthesis will
trim `v0..v3` as dead, so there is no area cost: the cost is that any future change to
MAC pipeline depth will produce wrong data rather than a stall or an error.

**The remaining 6 are informational and are recorded so they are not re-investigated.**

- `scaled_full[63:32]` (`fsm_controller.v:183`): the requant path computes
  `product = x_ext * mult_ext; scaled_full = product >>> 23; scaled = scaled_full[31:0]`.
  The truncation is unguarded but **provably cannot overflow**: `x` is 32-bit so
  `|x| ≤ 2³¹`, `mult` is declared 18-bit, giving `|product| < 2⁴⁹` and
  `|product >>> 23| < 2²⁶`: three bits of headroom inside 32 at the declared width, and
  far more at the actual multipliers (27743 / 25890 / 11882, all < 2¹⁵). Do not re-open
  this as a suspected overflow.
- `wbank_{0..3}_idx_full[5:4]` (`conv_engine.v:123-126`): 6-bit subtracts
  (`pre_cnt - 2/11/20/29`) whose low 4 bits are taken at lines 127-130. Deliberate
  mod-16 wrap; the discarded bits are the borrow on out-of-window counts.
- `pool_base[15:13]` / `pool_quad_off[15:13]` (`fsm_controller.v:211,215`): 16-bit
  address arithmetic narrowed to the 13-bit `pool_read_addr`. Consistent with
  `feature_buffer`'s 8192 depth.
- `pool_all_done` (`fsm_controller.v:223`): computed from four terms and referenced
  exactly once in the file: its own declaration. The pooling terminal condition is
  derived and discarded; termination actually happens via `pool_total`. Dead logic,
  reads as a refactor leftover.

*Confidence: high on the counts and locations*: taken directly from the lint log and
confirmed by reading each cited line. *Confidence: high on Finding A's synthesis
consequence*, since `bias_rom.v`'s presence in `VERILOG_FILES` and the absence of a
`bias_rom_bb.v` are both directly checkable. *Not measured:* the actual area and timing
cost of Finding A, which is exactly what Phase 1 must establish first.

### D-011: 2026-08-12, CLOSED (setup and hold met at 9 corners on the final layout, docs/evidence/sta_est_9corner_s2b_2026-10-30), Phase 1A's premise is wrong: the dividers are not on the critical path, `chan_cnt * chan_stride` is

**Analysis only. No RTL was changed.** This is the pre-change baseline Phase 1A was
supposed to have and did not.

**Baseline**: `canonical_v2/55-openroad-stapostpnr`, binding corner `max_ss_100C_1v60`:

| metric | value |
|---|---|
| Clock period | 30 ns |
| Setup WNS | +4.9087 ns |
| Hold WNS | +0.0918 ns (`min_ff_n40C_1v95`) |
| Setup / hold violations | 0 / 0 |
| Implied critical path | ≈ 25.09 ns → **≈ 39.9 MHz** |

That fmax is indicative only: shrinking the period re-runs CTS, so it does not scale
linearly and must not be quoted as a closure claim. Note also that the roadmap's Phase 1A
text asserts "31.25 MHz with ~25 ns of path", which is **internally inconsistent**: 25 ns
is 40 MHz. Use the figure above.

**Critical path startpoint: `u_conv.chan_cnt[2]` → `conv_img_rd_addr_w[11]`, slack
+4.909.** Endpoint resolved through `final/nl/mnist_cnn_top.nl.v` (the STA report shows
only flattened names such as `_41345_`; the antenna diode instances carry the readable
net). This is not a single outlier: the twelve worst paths in the design alternate
between exactly two startpoints:

- `u_conv.chan_cnt[2]` → `conv_img_rd_addr_w[6..11]`, slacks 4.909 / 5.148 / 5.265 /
  5.597 / 5.606 / 5.766. Monotonic in bit index: an adder carry chain.
- `u_fsm.state[3]` → six endpoints, slacks 5.050 … 5.748.

Startpoint frequency over all 1000 reported paths: `rst_synced` 318, `u_fsm.state[3]` 253,
`u_conv.state[5]` 88, `u_conv.pre_cnt[0]` 76, `u_conv.chan_cnt[2]` only 12. `chan_cnt` is
rare but owns the worst path.

**Finding 1: the roadmap's "kill the dividers first" premise is falsified.**

`fsm_controller.v:143-144`:

```verilog
wire [12:0] c1_base = (pixel_cnt / 10'd26) * 10'd28 + (pixel_cnt % 10'd26);
wire [12:0] c2_base = (pixel_cnt / 10'd11) * 10'd13 + (pixel_cnt % 10'd11);
```

`pixel_cnt` appears **zero times** in `max.rpt`, not as a startpoint, not anywhere,
across 1000 paths whose slacks span 4.909 to 21.878 ns. The divisors are constants, so
Yosys strength-reduces them to multiply-by-reciprocal plus shift; whatever that costs, it
lands with **> 21.9 ns of slack**.

The subtlety worth keeping: `img_base_addr` *is* in the same logic cone as the critical
path: `c1_base`/`c2_base` have exactly one consumer between them (`fsm_controller.v:147`
→ `img_base_addr`), which feeds the very adder the critical path terminates at. But it is
the **short** input to that adder; `chan_cnt` is the long one. Replacing the dividers with
row/col counters shortens a leg that already has ~17 ns of margin.

*Still worth doing for area and readability, not for fmax.* The replacement carries
`pixel_row`/`pixel_col` registers instead of recomputing the decomposition: reset
alongside `pixel_cnt` at all five reset sites (lines 229, 273, 281, 359, 537), wrap at both
increment sites (line 322 wrapping at 675 for CONV1, line 413 wrapping at 120 for CONV2),
after which `c1_base`/`c2_base` collapse to `pixel_row*28 + pixel_col` and
`pixel_row*13 + pixel_col`: constant shift-adds. Cost: a new failure mode where none
exists today, since `pixel_cnt` is currently the sole source of truth for that
decomposition and the counters must stay consistent across seven sites.

**Finding 2: the actual bottleneck is `conv_engine.v:109`.**

```verilog
wire [12:0] chan_base_addr = img_base_addr + chan_cnt * chan_stride;
```

`chan_stride` is a 13-bit *runtime port* from the FSM, so this synthesizes as a genuine
4×13 variable multiplier feeding a 13-bit adder: the carry ladder visible in the
`[6..11]` slack ordering. But it only ever takes two values (`fsm_controller.v:173`:
`assign conv_chan_stride = is_conv2_state_addr ? 13'd169 : 13'd0;`), so the product is
really `is_conv2 ? chan_cnt*169 : 0` with 169 constant. Collapsing it to a constant
multiply plus a mux removes the variable multiplier from the worst path in the design.
The sequential twin at `conv_engine.v:355` needs the same treatment.

**Finding 3: `chan_cnt * 9` is already fine; do not "fix" it.** The roadmap groups the
two multiplies together ("pipeline or pre-compute both"). They share the `chan_cnt`
startpoint and split immediately: sibling paths to different endpoints, not the same path:

| | `chan_cnt * chan_stride` | `chan_cnt * 9` |
|---|---|---|
| Expression | `conv_engine.v:109` `chan_base_addr` | `conv_engine.v:121` `chan_wrom_off` |
| Consumers | `:253` → `img_rd_addr` | `:210,212,214,216` → `rom_addr` |
| Sequential twin | `:355` `(chan_cnt+1)*chan_stride` | `:356` `(chan_cnt+1)*9` |
| Endpoint | `conv_img_rd_addr_w[*]` | `rom_addr` |
| In worst 1000 paths? | **yes, all six worst** | **no** |

`chan_cnt * 9` is a constant multiply synthesizing to `(x<<3)+x`. That is why it never
appears, and why the two must not be treated as one item.

**Finding 4: ~1.35 ns of the worst path is fanout repair before any arithmetic.**
`chan_cnt[2]/Q` arrives at 3.16 ns, then passes through two back-to-back fanout-33
buffers (`fanout964` `buf_4`, `fanout963` `clkbuf_8`) and does not reach the first real
gate until 4.54 ns: roughly 5% of the 30 ns budget. This is the same structural fanout
problem the roadmap files under 1C and `DRV_ANALYSIS.md` documents; 1A and 1C interact on
this path and should be measured together.

*Confidence: high.* All figures are read directly from
`canonical_v2/55-openroad-stapostpnr/max_ss_100C_1v60/max.rpt`, `summary.rpt`, and
`final/nl/mnist_cnn_top.nl.v`. *Falsifier:* a `report_checks` run that shows a `pixel_cnt`
startpoint with slack below the `chan_cnt[2]` path would overturn Finding 1. It is absent
from the worst 1000, so that would require the divider path to have been optimized away
differently under a changed configuration.

**Roadmap consequence: APPLIED 2026-08-13.** `docs/plan/MNIST_ASIC_Roadmap_v3.md` §1A
was titled "Kill the dividers (do this first: biggest single win)" and led with
`c1_base`/`c2_base`. It now leads with `chan_cnt * chan_stride`, carries the measured
baseline, and states explicitly that `chan_cnt * 9` must not be "fixed". Two further
propagations of the falsified premise were corrected in the same pass:

- The "Timing quality" scorecard row cited a bare 31.25 MHz; it now cites the constrained
  30 ns / 33.3 MHz and the +4.909 ns → ~39.9 MHz implied figure.
- The "Also unresolved: v2 quotes 31.25 MHz (32 ns) vs 30 ns / 33.3 MHz" note is now
  marked resolved. Three quantities were being conflated and **only two are real**: the
  30 ns constrained clock, and the ~39.9 MHz implied by `canonical_v2`'s WNS. The
  31.25 MHz figure is **not a measurement at all**: it is the reciprocal of the
  constrained period of `runs/sweep_32ns`, which stopped at step 43 (detailed routing)
  with no `final/` and no post-PnR STA. It must not be cited.

### D-012: 2026-08-13, the ten keys were the setup cause and the restore worked; the hold failures are an SDC change and were never config at all

`canonical_v4_restore` answers the question D-009 left open. It splits cleanly into two
results that had been running together under one label ("v3 is worse than v2").

**Premise correction first, because the reading that prompted this entry was wrong.**
The figures `−0.5356 / −6.1650 / 24` at `max_ss_100C_1v60` were read as v4's *setup*
numbers. They are v4's **hold** numbers. Setup and hold sit in adjacent column groups in
`summary.rpt` and are easy to cross. v4's setup at that corner is **+4.7245 ns with zero
violating paths**. Recorded because the misreading inverts the conclusion: it turns a
success into a regression.

**Result 1: the ten restored keys fixed setup. D-009 Finding 2 is confirmed and closed.**

| corner | run | setup WNS | setup TNS | setup vio | hold WNS | hold TNS | hold vio |
|---|---|---|---|---|---|---|---|
| max_ss | canonical_v2 | +4.9087 | 0.0000 | 0 | +0.0929 | 0.0000 | 0 |
| | v3_zerofix | +1.7572 | 0.0000 | 0 | −0.3782 | −6.0572 | 21 |
| | **v4_restore** | **+4.7245** | 0.0000 | 0 | −0.5356 | −6.1650 | 24 |
| min_ss | canonical_v2 | +5.9979 | 0.0000 | 0 | +0.2922 | 0.0000 | 0 |
| | v3_zerofix | +2.3954 | 0.0000 | 0 | −0.1434 | −0.9557 | 21 |
| | **v4_restore** | **+5.8608** | 0.0000 | 0 | −0.2713 | −1.8533 | 13 |
| nom_ss | canonical_v2 | +5.4739 | 0.0000 | 0 | +0.1940 | 0.0000 | 0 |
| | v3_zerofix | +2.1199 | 0.0000 | 0 | −0.2637 | −3.6951 | 21 |
| | **v4_restore** | **+5.2912** | 0.0000 | 0 | −0.3954 | −3.6658 | 18 |
| Overall | canonical_v2 | +4.9087 | 0.0000 | 0 | +0.0918 | 0.0000 | 0 |
| | v3_zerofix | +1.7572 | 0.0000 | 0 | −0.3782 | −6.0572 | 63 |
| | **v4_restore** | **+4.7245** | 0.0000 | 0 | −0.5356 | −6.1650 | 55 |

Setup went +1.7572 → +4.7245 against v2's +4.9087: **96% of the margin recovered, zero
setup violations in any corner**. The ~3.15 ns loss D-009 attributed to the ten silently
reverted keys was correctly attributed. v4's worst setup path is startpoint `_41292_` at
**+4.7245 MET**.

*Corollary:* the question "is `SYNTH_STRATEGY DELAY 3` or `PL_TARGET_DENSITY_PCT 62` the
cause" **dissolves**, nothing regressed on setup, so there is nothing to attribute. The
residual 0.18 ns gap to v2 is real but small and is confounded with the macro views
(below); do not attribute it to a single key without a controlled run.

**Result 2: the hold failures are not config, not floorplan, and not the macro views.
They are an SDC change, and they are entirely on I/O.**

Every hold violator is a **top-level input port**. `of which reg to reg = 0` in every
corner of every run. Classifying `min.rpt` startpoints at `max_ss_100C_1v60`: 971
flip-flop, 29 input port, and **every violating path is an AXI slave port**:
`s_awaddr[3]` (7 paths), `s_araddr[1]` (4), `s_wdata[2,3,5,6,7,8,9]`, `s_wvalid`. Not one
internal path fails hold in any run.

The cause is the 0E SDC merge. `canonical_v2` ran against the SDC at `86767a7`:

```tcl
set_input_delay  2.0 -clock clk [remove_from_collection [all_inputs] [get_ports clk]]
set_output_delay 2.0 -clock clk [all_outputs]
```

The current SDC (`3e42e4f`) adds a line that did not exist then:

```tcl
set_driving_cell -lib_cell sky130_fd_sc_hd__inv_2 -pin Y [all_inputs]
```

and its own header records the intent: *"ADDED set_driving_cell on all inputs (v1 assumed
ideal drivers)."* **`canonical_v2`'s zero hold violations were obtained under ideal input
drivers.** Modelling a real `inv_2` puts genuine transition time on the I/O paths, and the
AXI input hold checks fail: with one `set_input_delay 2.0` serving both min and max
analysis, since there is no `-min`/`-max` split.

This is the same shape as the macro-views story: **the number got worse because the
constraint got more realistic, not because the design did.** It also means "canonical_v2 is
the only hold-clean run this project has" (stated in D-009) is true but misleading, and
should not be read as a design regression since.

**Finding 3: `−0.5356` vs `baseline_v3b`'s `−0.5346` is a coincidence, and not even the
same kind of check.**

| | baseline_v3b −0.5346 | v4_restore −0.5356 |
|---|---|---|
| Check | **setup** | **hold** |
| Startpoint | `_38553_`: internal flip-flop | `s_wdata[8]`: top-level input port |
| Corner | max_ss_100C_1v60 | max_ss_100C_1v60 |

Two different timing checks and two different startpoint classes. The four-digit agreement
is chance. Do not build an argument on it.

**Finding 4: every v2-vs-later comparison has the macro views as an uncontrolled
variable.** `canonical_v2` is the **only** run on the old views:

| run | EXTRA_LEFS | EXTRA_GDS | MACRO_PLACEMENT_CFG |
|---|---|---|---|
| canonical_v2 | `pnr/openlane/` | `macro_gds/` | `macro_placement.cfg` |
| baseline_v3b | `macro_views_v2/` | `macro_gds_v2/` | `macro_placement_v2.cfg` |
| canonical_v3_postfix | `macro_views_v2/` | `macro_gds_v2/` | `macro_placement_v2.cfg` |
| canonical_v3_zerofix | `macro_views_v2/` | `macro_gds_v2/` | `macro_placement_v2.cfg` |
| canonical_v4_restore | `macro_views_v2/` | `macro_gds_v2/` | `macro_placement_v2.cfg` |

This is exactly what repo-notes.md's "never quote a closure claim without naming the run"
guards against, and it is why the residual 0.18 ns setup gap must not be pinned on a
config key.

**Finding 5: v4 vs v2 is not a controlled comparison either, and neither is any other
pair in this entry.** `canonical_v4_restore` differs from `canonical_v2` by **at least
three independent things at once**:

1. the ten restored config keys (now equal: no longer a variable),
2. the **macro views** (`macro_views_v2` + `macro_gds_v2` + `macro_placement_v2.cfg`
   versus v2's originals), and
3. the **SDC** (`3e42e4f` with `set_driving_cell`, versus `86767a7` without),

plus the two deliberately-kept deltas `DESIGN_REPAIR_REMOVE_BUFFERS: false` (`5fad772`)
and the RTL itself (`d164941`'s `fc_layer` fix, which v2 predates).

So the strict reading of Result 1 is narrower than "the restore reproduced v2": it is
"restoring the ten keys recovered setup margin from +1.7572 to +4.7245 **on the current
macro views and current SDC**". Whether v2's exact +4.9087 is reachable at all on the
real views is **untested**, and the 0.18 ns gap has at least two candidate causes
(views, SDC) before any config key is implicated. Likewise, Result 2's SDC attribution is
supported by the port-class evidence and the `git show` diff, not by v4-vs-v2 arithmetic,
which cannot isolate it.

**The general lesson, which this project has now hit three times** (D-009's ten keys,
D-011's divider premise, and this entry): a run tagged as "the same but for X" in this
repo has usually differed by more than X. Enumerate the resolved-config and SDC deltas
*before* attributing a number to a cause.

**Finding 6: `canonical_v4_restore` completed, exit 0. Physical signoff is clean.**

| check | v4_restore | canonical_v2 |
|---|---|---|
| Magic DRC | **0** | 0 |
| KLayout DRC | **0** | 0 |
| Route DRC | **0** (32882 → 0 over 8 iterations) | 0 |
| LVS errors | **0** (0 device / net / pin / property differences) | 0 |
| KLayout XOR | **0** | - |
| Antenna violating nets | **4** | **1** |
| Setup WNS | +4.7245, 0 violations | +4.9087, 0 |
| Hold WNS | −0.5356, violations | +0.0918, 0 |
| Instances | 105,440 | 82,636 |
| of which antenna diodes | 19,881 | 20,009 |

*Log-reading hazard.* The checker output prints `WARNING Hold violations found`
immediately followed by `VERBOSE No hold violations found`: different corner groups
reported in sequence, not a contradiction. Grepping this log for "No hold violations
found" yields a **false clean**. `summary.rpt` and `final/metrics.csv` are authoritative.

**Finding 7: the antenna 1 → 4 change is NOT caused by any antenna setting. All three
candidates are byte-identical between the runs.**

The four violating nets in v4, from `46-openroad-checkantennas-1/reports/antenna.rpt`:

| net | violating pin | cell | layer | check | required |
|---|---|---|---|---|---|
| `u_conv.a_r[5]` | `_36346_/A_N` | `nand2b_1` | met1 | Side area | 400 |
| `u_conv.rom_data[4]` | `_38717_/A` | `and3_1` | met2 | Side area | 400 |
| `u_fc.mac_en` | `fanout602/A` | `clkbuf_4` | met1 | Side area | 400 |
| `net428` | `_32334_/D` | `or4_1` | met1 | Side area | 400 |

`canonical_v2`'s single violation: `net940`, pin `_33285_/B` (`or2_1`), **met1, Side area,
required 400**: the *same class*. It is four instances of
the one v2 already had.

*Are they on macro pins?* **No.** All four violating pins are standard-cell inputs. One
*net* is macro-driven: `u_conv.rom_data[4]` is `weight_data_w`, driven by
`u_weight_rom.data_out` (`mnist_cnn_top.v:179-182`), but the violation is reported at a
std-cell gate pin downstream, not at the macro pin. Note separately that
`60-odb-checkdesignantennaproperties` warns the top cell has 22 input pins without antenna
gate information and 32 output pins without antenna diffusion information, so port-level
antenna checking is incomplete in both runs.

*The three named candidates, compared directly in `resolved.json`:*

| key | canonical_v2 | v4_restore | same? |
|---|---|---|---|
| `DIODE_INSERTION_STRATEGY` | *absent* | *absent* | yes |
| `GRT_ANTENNA_MARGIN` | 10 | 10 | yes |
| `RUN_HEURISTIC_DIODE_INSERTION` | True | True | yes |
| `RUN_ANTENNA_REPAIR` | False | False | yes |
| `DIODE_ON_PORTS` | in | in | yes |
| `GRT_ANTENNA_ITERS` | 3 | 3 | yes |
| `GRT_ADJUSTMENT` / `GRT_OVERFLOW_ITERS` | 0.05 / 50 | 0.05 / 50 | yes |
| `PL_TARGET_DENSITY_PCT` / `FP_CORE_UTIL` / `DRT_OPT_ITERS` | 62 / 30 / 64 | 62 / 30 / 64 | yes |

**None of DIODE_INSERTION_STRATEGY, GRT_ANTENNA_MARGIN, or routing density is
responsible**: every one is identical. Diode count actually went *down* slightly
(20,009 → 19,881), which is inconsistent with a weakened insertion strategy and consistent
with a different routing solution.

By elimination, the cause is the remaining v4-vs-v2 deltas from Finding 5: the **macro
views / macro placement**, the SDC, and the `d164941` RTL, all of which change placement
and therefore routing topology. Antenna side-area ratio is a pure routing-geometry
outcome. *Confidence: high on the exclusions* (direct config comparison); *medium on the
attribution*, which is elimination plus mechanism, not a controlled experiment. The
controlled test would be v2's macro views with v4's config.

**Finding 8: latent, and the same class as D-009: antenna repair has never run.**

`config.json:54` sets `"DIODE_INSERTION_STRATEGY": 4`. OpenLane 2 deprecates that variable
and migrates it (`openlane/config/config.py:936-943`) by force-writing three others:

```python
mutable["GRT_REPAIR_ANTENNAS"] = False
mutable["RUN_HEURISTIC_DIODE_INSERTION"] = False
mutable["DIODE_ON_PORTS"] = "none"
if dis in [3, 6]: mutable["GRT_REPAIR_ANTENNAS"] = True
if dis in [4, 6]: mutable["RUN_HEURISTIC_DIODE_INSERTION"] = True
                  mutable["DIODE_ON_PORTS"] = "in"
```

`GRT_REPAIR_ANTENNAS` is the deprecated alias for **`RUN_ANTENNA_REPAIR`, whose default is
`True`** (`openlane/flows/classic.py:172-178`). Strategy 4 is not in `[3, 6]`, so the
migration leaves it `False`: **silently disabling the `OpenROAD.RepairAntennas` step,
overriding a default that would otherwise have enabled it.** Confirmed `False` in the
resolved config of both runs, so this is true of `canonical_v2` and of the taped-out GDS.

This does **not** explain 1 → 4, since it is identical in both runs. It is recorded because
it is the third instance of the same defect class: a deprecated variable in `config.json`
silently determining behaviour that nobody chose, invisible to a grep for the modern key.
**Not fixed**: enabling antenna repair is a deliberate change with its own PPA
consequences and belongs in its own run.

*Confidence: high.* All figures read directly from each run's
`*stapostpnr*/summary.rpt`, `max_ss_100C_1v60/{max,min}.rpt`, and `resolved.json`; the SDC
comparison is `git show 86767a7:syn/constraints.sdc` against the working tree.
*Falsifier for Result 2:* a run on the current config with `set_driving_cell` removed (or
with `-min`/`-max` input delays) that still shows I/O hold violations would refute the SDC
attribution.

**Next, and NOT yet done: neither is a config revert:**

1. Split `set_input_delay` into `-min`/`-max` rather than one value serving both checks.
2. Decide whether `inv_2` is the right driver model for AXI ports that are in reality
   driven by a testbench or an off-chip master. The hold result follows from that choice,
   so the choice should be made deliberately and written down, not inherited.

### D-013: 2026-08-13, CLOSED (hold met at all 9 corners on the final layout, worst +0.0643 ns at max_ff, docs/evidence/sta_est_9corner_s2b_2026-10-30), realistic I/O delays cleared all 55 ss-corner hold violations; 7 residuals relocated to tt/ff

`canonical_v5_iodelay` tests D-012's follow-up 1. One SDC change, nothing else:
`set_input_delay` split to `-max 6.0 / -min 0.3`, `set_output_delay` to
`-max 6.0 / -min 0.0`. `set_clock_uncertainty -hold` deliberately left at 0.25 so the
input-delay effect is isolated (that reduction remains a separate, still-untaken change
worth ~0.15 ns). Post-PnR STA landed 4592 s in; the run's DRC/LVS tail was still going
when this was written.

**Result: the ss corners are hold-clean, and better than `canonical_v2` at the binding
corner.**

| corner | run | setup WNS | setup vio | hold WNS | hold TNS | hold vio |
|---|---|---|---|---|---|---|
| max_ss | canonical_v2 | +4.9087 | 0 | +0.0929 | 0.0000 | 0 |
| | v4_restore | +4.7245 | 0 | −0.5356 | −6.1650 | 24 |
| | **v5_iodelay** | **+4.2719** | 0 | **+0.1095** | 0.0000 | **0** |
| min_ss | canonical_v2 | +5.9979 | 0 | +0.2922 | 0.0000 | 0 |
| | v4_restore | +5.8608 | 0 | −0.2713 | −1.8533 | 13 |
| | **v5_iodelay** | **+5.7975** | 0 | **+0.3537** | 0.0000 | **0** |
| nom_ss | canonical_v2 | +5.4739 | 0 | +0.1940 | 0.0000 | 0 |
| | v4_restore | +5.2912 | 0 | −0.3954 | −3.6658 | 18 |
| | **v5_iodelay** | **+5.0884** | 0 | **+0.2469** | 0.0000 | **0** |

Setup cost is the expected ~0.45 ns from `-max` 2.0→6.0, with zero setup violations in any
corner. **Output ports, now measured rather than unreported** (via
`scripts/sta_io_report.sh`, which reproduces v5's signoff exactly at +4.271946 / +0.109523):
setup worst `s_wready` +21.7799 → **+17.7299** (−4.05, the `-max` change), hold worst
`s_bvalid` +5.7577 → **+3.6931** (−2.06, the `-min` change). Both comfortable, neither near
violating.

**A note on the prediction.** D-012's commit predicted −2.2356 by applying v5's constraints
to v4's *placement*. The run landed at +0.1095 in that corner. The static prediction bounds
the **unrepaired** case only: it says nothing about what CTS and hold repair will recover
once they run under the new constraints. Do not quote such a prediction as an expected
outcome.

---

#### D-013-A, closed with D-013: the residual 7 hold violations in tt/ff

**This design is not hold-clean overall.** The violations did not disappear; they
**relocated out of the ss corners and shrank by an order of magnitude**: worst
−0.5356 → −0.0837, TNS −6.1650 → −0.1317, count 55 → 7.

| corner | hold WNS | hold vio |
|---|---|---|
| max_tt_025C_1v80 | **−0.0837** | **3** |
| max_ff_n40C_1v95 | **−0.0607** | **3** |
| nom_ff_n40C_1v95 | **−0.0015** | **1** |
| nom_tt_025C_1v80 | +0.0020 | 0 |
| min_tt_025C_1v80 | +0.0674 | 0 |
| min_ff_n40C_1v95 | +0.0469 | 0 |
| all three ss | positive | 0 |

`of which reg to reg = 0`, still entirely I/O paths, as in D-012.

**Hypothesis A: margin.** `PL_RESIZER_HOLD_SLACK_MARGIN` is `0.1` and
`GRT_RESIZER_HOLD_SLACK_MARGIN` is `0.05`. All three residuals (0.0837, 0.0607, 0.0015)
are **smaller than the 0.1 margin**, so a repair that actually achieved that margin at
these corners would have cleared them. *Weakened by its own evidence:* `nom_tt` finishes at
**+0.0020**, not +0.1: the margin is not being achieved even where repair appears to have
worked, so "margin too small" does not fit on its own.

**Hypothesis B: corner selection, the stronger one.** `RSZ_CORNERS` is **`None`** while
`STA_CORNERS` lists all nine, and `DEFAULT_CORNER` is `nom_tt_025C_1v80`. If the resizer
optimizes against a single corner rather than the full MCMM set, residuals elsewhere are
the expected outcome. The tt corners bracket zero almost exactly: `nom_tt` +0.0020,
`min_tt` +0.0674, `max_tt` −0.0837, which is the signature of repair driving one corner to
*just* non-negative and stopping. *Falsifier:* set `RSZ_CORNERS` to the full corner list and
re-run; if B is right the residuals clear, at some setup and area cost.

> **CORRECTED 2026-08-13 by D-013-C: read that before acting on this.** Hypothesis B is
> *directionally* right (corner selection is the cause) but wrong in mechanism, and **the
> falsifier stated above is a no-op that would have proved nothing.** The resizer does not
> optimize against "a single corner"; it optimizes against three (`nom_tt`, `nom_ss`,
> `nom_ff`), and setting `RSZ_CORNERS` to the full nine-corner list would dedup straight
> back to those same three. The reasoning above (inferring the mechanism from the shape of
> the tt bracket rather than from the tool) is exactly the failure mode this journal keeps
> recording. The measured mechanism and the experiment that actually bites are in D-013-C.

**Also observed, effect not verified:** `TIMING_VIOLATION_CORNERS` is `['*tt*']` while
`HOLD_VIOLATION_CORNERS` is `None`. If that filter governs what the violation checkers
*report*, then only the 3 `max_tt` residuals would be flagged and the 3 `max_ff` + 1
`nom_ff` would pass silently. This is **not confirmed**: earlier runs' checkers did warn
about `ss` corners, which is inconsistent with a strict `*tt*` filter, and v5 had not
reached its checker steps when this was written. Worth resolving before anyone treats a
green checker as proof of hold closure.

**Nothing fixed.** Both hypotheses are corrections to flow configuration with their own PPA
consequences and belong in their own runs.

---

#### Phase 3 (MCMM): a question this project can now answer from its own data

*"Which corner does hold repair optimize against, and what does it leave behind?"* is no
longer a textbook question here: `canonical_v4_restore` and `canonical_v5_iodelay` are a
matched pair that differ **only** in I/O constraints, with per-corner hold slack recorded
for all nine corners in both. Between them they show the violation set moving from
`ss` to `tt`/`ff` while shrinking 55 → 7, with `RSZ_CORNERS` unset throughout.

That is a real MCMM exercise with real data behind it, and it belongs in **Phase 3B
(Multi-Corner Multi-Mode signoff harness)** in `docs/plan/MNIST_ASIC_Roadmap_v3.md`. The
concrete experiment is the one in **D-013-C**: `RSZ_CORNERS` set to the **`max_*` triplet**,
not the full nine-corner list: compared against v5 on per-corner hold slack, setup slack and
instance count. It is one of the few places in this project where the interesting question,
the baseline, and the controlled comparison all already exist.

---

#### D-013-B: v5 FAILED the flow: `OPENLANE EXIT=2`, gated by hold at `max_tt`

`canonical_v5_iodelay` ran all 75 steps and then **quit non-zero**:

```
ERROR  One or more deferred errors were encountered:
       Hold violations found in the following corners:
       * max_tt_025C_1v80
ERROR  OpenLane will now quit.
```

**This is the first time hold has actually gated in this project.** The mechanism is the
error/warning split in `openlane/steps/checker.py:530-585`: violations at corners matching
the configured wildcards go to `err_violating_corner` and `raise DeferredStepError`;
everything else goes to `warn_violating_corner` and is only warned about. v5 ran under the
sky130 default `TIMING_VIOLATION_CORNERS = ["*tt*"]`, so its 7 residuals split:

| corner | hold vio | matches `*tt*` | outcome |
|---|---|---|---|
| `max_tt_025C_1v80` | 3 | **yes** | **`DeferredStepError`: flow fails** |
| `max_ff_n40C_1v95` | 3 | no | warning only |
| `nom_ff_n40C_1v95` | 1 | no | warning only |

**The asymmetry is the finding.** `canonical_v4_restore` exited **0** with **55** hold
violations, because every one was in an `ss` corner the filter ignored. `canonical_v5_iodelay`
exits **2** with **7**, because 3 of them happen to land in a gating corner. The gate was
never measuring how bad hold was: only *where* it was. The Group A widening to
`["*tt*","*ss*","*ff*"]` (commit `ef4e8fb`) removes this; v5 predates it and could not
benefit.

`Checker.MaxSlewViolations` warned at all eight corners and did **not** gate, confirming the
`corner_override = [""]` (match-none) behaviour that Group A relied on when widening: the
934 slew violations do not start failing runs.

**Consequence: v5 has no physical signoff.** The flow quit before promoting artifacts, so
there is **no `final/` directory**: no GDS, no `metrics.csv`, no DRC / LVS / XOR / antenna
results for this run. The step-55 STA is unaffected and everything in D-013 and D-013-A
stands; there is simply no physical result to cite for v5. Anyone wanting v5's GDS must
re-run it, and after `ef4e8fb` that re-run will gate on `ss` and `ff` too.

**Measurement hazard: two ways the exit code lied, both mine.**

1. *The task-completion notification reported "exit code 0" for a run that exited 2.* The
   launch command is `python3 -m openlane … > log 2>&1; echo "OPENLANE EXIT=$?"`. The
   harness reports the exit status of the **whole compound command**, and the trailing
   `echo` always succeeds. **Never read a run's success from that notification.** The same
   caveat applies to `canonical_v4_restore`'s "exit code 0" notification: that run really
   did succeed, but the notification was not the evidence; its `final/metrics.csv` was.
2. *The watcher armed to catch this could never have fired correctly.* It grepped the
   **log** for `OPENLANE EXIT`, but that string is produced by the `echo` *after* the
   redirect, so it only ever lands in the harness task-output file. The watcher would have
   spun until its `pgrep` fallback fired the wrong branch (`V5_PROCESS_GONE`, "died or was
   killed") on a run that had exited normally. Stopped and not re-armed.

   *Correct form for next time:* have the launched command write its own status into the
   log (`…; echo "OPENLANE EXIT=$?" >> "$LOG"`) or watch for OpenLane's own terminal
   strings (`OpenLane will now quit` / the flow-complete banner) rather than a marker the
   redirect cannot capture.

This is the fifth broken checker this project has produced, and the second one I wrote
(see D-008's tally). The rule it re-teaches is D-008's: *validate the instrument before
believing the measurement*, including when the instrument is a three-line shell loop.

---

#### D-013-C, measured: the hold resizer never sees the corners that fail, and the D-013-A falsifier was a no-op

Analysis only, no run, no edits. This supersedes D-013-A's Hypothesis B.

**Which corners does the hold resizer optimize against? Exactly three.** Read directly from
both resizer steps' `_env.tcl` in `canonical_v5_iodelay`:

```
RSZ_CORNER_0 = nom_tt_025C_1v80
RSZ_CORNER_1 = nom_ss_100C_1v60
RSZ_CORNER_2 = nom_ff_n40C_1v95
```

**Why, and why `RSZ_CORNERS` is a red herring.** `ResizerStep.run`
(`openlane/steps/openroad.py:1985`) does `corners = self.config["RSZ_CORNERS"] or
self.config["STA_CORNERS"]`, so an unset `RSZ_CORNERS` already means **all nine** corners,
not one. It then **dedups by liberty-file set**:

```python
lib_set = frozenset(libs)
if lib_set in lib_set_set:   # "Liberty files for '<corner>' already accounted for- skipped"
    continue
```

`nom`/`min`/`max` are **RC/parasitic** corners, not liberty corners: all three `*_tt_*`
corners share `sky130_fd_sc_hd__tt_025C_1v80`. Nine corners therefore collapse to three
liberty sets; first-seen wins; `STA_CORNERS` lists the `nom_*` variants first. **The `min_*`
and `max_*` RC corners are never presented to the resizer at all.**

This maps one-to-one onto where v5's residuals are:

| corner | resizer analyses it? | v5 hold WNS | vio |
|---|---|---|---|
| nom_tt | **yes** | +0.0020 | 0 |
| nom_ss | **yes** | +0.2469 | 0 |
| nom_ff | **yes** | −0.0015 | 1 |
| min_tt / min_ss / min_ff | no | +0.0674 / +0.3537 / +0.0469 | 0 |
| **max_tt** | **no** | **−0.0837** | **3** |
| max_ss | no | +0.1095 | 0 |
| **max_ff** | **no** | **−0.0607** | **3** |

**6 of the 7 violations are in corners the resizer never analyzed.**

**Correction to D-013-A.** Its falsifier ("set `RSZ_CORNERS` to the full corner list and
re-run") **would have changed nothing**: the dedup collapses the nine straight back to the
same three `nom_*` representatives. Had it been run, a null result would have been read as
"corner selection is not the cause", which is the opposite of the truth. The experiment that
actually bites is:

```json
"RSZ_CORNERS": ["max_tt_025C_1v80", "max_ss_100C_1v60", "max_ff_n40C_1v95"]
```

which makes `max_*` the first-seen representative of each liberty set, putting the parasitics
that actually produce the violations in front of the resizer.

**A second, independent cause: estimated vs extracted parasitics.** The resizer runs on
`estimate_parasitics -placement` (post-CTS) and `-global_routing` (post-GRT); signoff STA
uses RCX-extracted SPEF. The logs show it:

- post-CTS (step 36): `Found 2061 endpoints with hold violations` → `Inserted 2005 hold buffers`
- post-GRT (step 42): `No hold violations found`: nothing left to do
- signoff STA (step 55): **7 violations**

`nom_ff` (−0.0015) is a corner the resizer *did* analyse and declared clean. That one is not
corner coverage: it is estimated-vs-extracted RC. **So corner retargeting alone is not
guaranteed to reach zero either.**

**Would raising `PL_RESIZER_HOLD_SLACK_MARGIN` above 0.0837 clear the residuals? No, and
0.0837 is the wrong target.** The margin only acts at `nom_*`, so clearing `max_*` requires
the resizer to *over-achieve* at `nom_*` by the nom→max gap:

| liberty | nom slack | max slack | gap to close |
|---|---|---|---|
| tt | +0.0020 | −0.0837 | **0.0857** |
| ff | −0.0015 | −0.0607 | **0.0592** |
| ss | +0.2469 | +0.1095 | 0.1374 (already clean) |

The decisive evidence against this lever: **the margin is already `0.1` and `nom_tt`
finished at +0.0020.** The mechanism is falling ~0.098 short of the margin it already has,
measured at signoff. Raising the number asks for more from something already not delivering
what it is asked for, and it is not free: 2005 hold buffers are already inserted, with
timing-repair buffers at 3344 instances / 31368.84 area units. Note also that the *final*
word belongs to the post-GRT resizer, whose margin is `GRT_RESIZER_HOLD_SLACK_MARGIN = 0.05`,
not the post-CTS `0.1`.

**Ranked levers, neither taken:**

1. **`RSZ_CORNERS` → the `max_*` triplet.** Direct: puts the failing parasitics in front of
   the resizer. Expected cost: more hold buffers, some setup and area.
2. Raise the hold margin. Blunt and indirect; only defensible as a fallback, and its own
   evidence argues against it.

Each is a single-key change and belongs in its own run: the lesson D-009, D-011 and D-012
have each already taught at cost.

**Do not start either run before deciding what "done" means.** After commit `ef4e8fb`
widened `TIMING_VIOLATION_CORNERS` to `["*tt*","*ss*","*ff*"]`, all seven residuals gate, so
any re-run that does not clear every one of them fails the flow and produces no `final/`
(the D-013-B outcome, harder). The widening is correct and should stay; it just means the
next run has to actually fix hold rather than relocate it.

---

#### D-013-D: `RSZ_CORNERS` is structurally incapable of fixing this; a verified null result

`canonical_v6_rszcorners` set `RSZ_CORNERS` to the `max_*` triplet: one variable, commit
`13b90e5`. It failed the same way (`OPENLANE EXIT=2`, gated on hold, no `final/`), and the
informative part is that it failed **identically**.

**The manipulation demonstrably took effect.** Both resizer steps received the retargeted
corners:

```
RSZ_CORNER_0 = max_tt_025C_1v80     (v5 had nom_tt_025C_1v80)
RSZ_CORNER_1 = max_ss_100C_1v60
RSZ_CORNER_2 = max_ff_n40C_1v95
```

**And nothing moved.** `diff` of v5's and v6's `55-openroad-stapostpnr/summary.rpt` reports
**no differences**: byte-identical across all nine corners. Resizer behaviour is identical
too: post-CTS `Found 2061 endpoints with hold violations` → `Inserted 2005 hold buffers`;
post-GRT `No hold violations found`. Same 7 violations, same corners, same slacks.

**Why: the lever is dead by construction, not unlucky.**
`scripts/openroad/common/resizer.tcl:14-42` (`load_rsz_corners`) consumes `RSZ_CORNER_N`
for exactly two things: the corner *name* and its *liberty files*. The liberty behind both
labels is the same file:

| run | `RSZ_CORNER_0` name | liberty |
|---|---|---|
| v5 | `nom_tt_025C_1v80` | `sky130_fd_sc_hd__tt_025C_1v80.lib` |
| v6 | `max_tt_025C_1v80` | `sky130_fd_sc_hd__tt_025C_1v80.lib` |

`nom`/`min`/`max` are **RC corners, not liberty corners**: they differ only in *extracted
parasitics*. The resizer never reads SPEF; it calls `estimate_parasitics` and computes its
own. So retargeting `RSZ_CORNERS` changed the corner's label and nothing else. **The axis
that distinguishes the failing corners is invisible to the resizer by construction.**

This retires D-013-C's Lever 1, not as "didn't help this time" but as *cannot help*.

**Methodological note: two null results, only one of which proves anything.**

D-013-A originally proposed setting `RSZ_CORNERS` to all nine corners. D-013-C showed that
would dedup straight back to the same three `nom_*` representatives, so it would have
produced a **null result because the manipulation never reached the resizer at all**. Read
naively, that null says "corner selection is not the cause", which is *the correct-looking
conclusion for entirely the wrong reason*, and it would have sent the investigation off
toward the margin lever on false evidence.

The `max_*` experiment produced a null result too. The difference is that here the
manipulation was **verified to have landed**: `RSZ_CORNER_0/1/2` were read back out of the
step's own `_env.tcl` and confirmed changed, before the outcome was interpreted. Only then
does "no change in the result" license the conclusion "this input does not control that
output".

**The rule: a null result is evidence only if you can show the independent variable actually
changed at the point of use.** Otherwise you have measured your own plumbing. This project
has now produced five broken checkers and one no-op-experiment-narrowly-avoided; the
difference each time was reading back the actual value rather than trusting the config.

**Remaining levers, re-ranked after v6.**

1. A post-RCX hold repair pass, structurally the correct fix. It is the only candidate
   that puts *extracted* parasitics in front of the resizer, which is precisely the axis
   every corner-selection knob cannot reach. All seven residuals exist because the resizer
   optimised against estimates and signoff measured extraction; nothing that leaves that
   ordering intact can close the gap except by luck. **Not attempted.**
2. Raise the hold margin (`PL_RESIZER_HOLD_SLACK_MARGIN` 0.1 / `GRT_RESIZER_HOLD_SLACK_MARGIN`
   0.05). Now clearly a *compensation* for estimation error rather than a fix: it would have
   to over-buffer at estimated corners by enough to survive extraction. D-013-C's evidence
   already argues against it: the margin is 0.1 and `nom_tt` still finished at +0.0020,
   and v6 adds that the estimate/extract gap, not corner choice, is what it would be
   fighting. Defensible only as a blunt fallback.
3. ~~`RSZ_CORNERS` retargeting~~: **retired by this entry.**

### D-014: 2026-08-13, Phase 0 closed: final status of 0A–0H

| Item | Status | Evidence |
|---|---|---|
| **0A** Pooling pipeline | **CLOSED** | Gate already met; D-008 also showed the apparent POOL1 defect was three measurement bugs, not RTL. |
| **0B** Make the test suite capable of failing | **CLOSED** | `d72678f`. Five stage sweeps in `tb/test_top/test_single_image_trace.py` converted from logging to asserts. Demonstrated **both ways**: clean → `TESTS=1 PASS=1`, sweeps `0/5408`, `0/1936`, `0/400`, `0/32`+`0/32`, `0/10`; injected CONV1 fault → `MAKE EXIT=2`, `PASS=0 FAIL=1`, `AssertionError: CONV1: 1/5408 … First: (59, 7, 0, 7, 3, 1, 0)`. |
| **0C** False `CONFIRMED:` claims in RTL | **SUPERSEDED** | Unchanged in this pass. |
| **0D** Signoff manifest | **CLOSED** | `45823eb`. `gen_signoff.py` extended with fanout/slew/cap/disconnected-pin (all four verified present in `canonical_v4_restore/final/metrics.csv` first), per-corner DRV table, and per-corner setup/hold **violation counts**. Manifest regenerated against `canonical_v4_restore` with zero `NOT FOUND` placeholders. |
| **0E** Provenance chain | **CLOSED** | One canonical SDC at 30 ns (`3e42e4f`); D-009 established `canonical_v2` *is* reproducible from a committed config, retracting the suspicion that it was not. |
| **0F** Repo hygiene | **CLOSED** | `rtl/conv/conv_engine.v.bak` deleted (`a5f1954`): a stale duplicate `conv_engine` predating `d164941`, exactly the glob hazard repo-notes.md warns about. |
| **0G** Validate the checkers | **CLOSED** | `flow_guard --check-modules` made a gate that can pass (`fbec134`); `--check-keys` added (`ef4e8fb`), introspecting 330 OpenLane variables / 117 aliases, shown to fail on the old config and on an injected `FP_IO_MODE`, and to pass on the current one. |
| **0H** Restore the broken build paths | **CLOSED** | `cd tb/test_top && make MODULE=test_single_image_trace` runs end-to-end and reports `PASS`: exercised repeatedly under 0B. |

**Two findings from 0D worth carrying forward, because both were silent:**

1. `gen_signoff.py` reported only `timing__setup__wns`, which OpenLane clamps to `0.0`
   when no slack is negative, so the manifest printed **"Setup WNS: 0.0"** for a design
   with **+4.72 ns** of margin. `__ws` is the actual margin; both are now emitted and
   labelled.
2. A zero flow exit code is **not** evidence of timing closure. See D-013-B: OpenLane's
   checkers gate only on corners matching `TIMING_VIOLATION_CORNERS`, so
   `canonical_v4_restore` exited 0 with 55 hold violations. The manifest now reports hold
   per corner and says this explicitly.

**Phase 0 is closed. Phase 1 timing work remains open**, and is not blocked by any of the
above: D-013-A/D-013-D leave 7 I/O hold residuals unfixed, with a post-RCX repair pass as
the only structurally correct remaining lever.

### D-016: 2026-08-14, CLOSED, model/RTL divergence was an unquantized golden file, not hardware

**Symptom.** `run_batch_analysis.py` scored 490/500 against RTL's 497/500, with only
2 of 3 misses shared and 8 model-only failures, 5 of which predicted class 8.

**Two defects, both in the Python reference path.**

1. *Wrong FC dimensions.* The script reshaped fc1 to (128,400) and fc2 to (10,128).
   The weights are 12800 and 320 elements: 400x32 and 32x10. Those reshapes raise
   ValueError, so `batch_results.json` (2026-07-07) predates the edit and was never
   reproducible. Corrected to (32,400) and (10,32): 484/500 -> 490/500.
   `full_golden_model.py` was never affected; it has always used 32.

2. *Unquantized input.* `tb/golden_outputs_real500.txt` stores RAW MNIST bytes
   (verified: 668 zeros in row 0, max 255), while `tb/golden_outputs.txt` stores
   pre-quantized INT8 from `regenerate_golden_outputs()`. Same naming convention,
   opposite content. The RTL TB applies quantize_pixel() (norm -> mean/std ->
   /0.02221643 -> round -> clip) to raw bytes before AXI write; the model applied
   nothing. Applying the identical transform: 490/500 -> **497/500, miss set
   [(340,5,3),(449,3,5),(460,5,9)]: identical to RTL, image for image.**

**Ruled out on evidence, not assumption.** The pool2->fc1 flatten order was tested
directly: CHW vs HWC on all 8 divergent images. HWC never recovered the true label
and was worse on every image. The model's CHW flatten is correct.

**Status.** RTL bit-matches the integer golden model on all 500 images including
all 3 misclassifications. The 3 errors are quantization loss. No RTL defect existed.

### D-017: 2026-08-14, CLOSED, the 421/1936 CONV2 sweep failure was the undriven img_rd_bank

`docs/evidence/mismatch_extract.txt` (2026-08-11, now annotated STALE) recorded
`CONV2 FULL SWEEP RESULT: 421/1936 mismatches` while CONV1 was clean at 0/5408.
Cause, per the fix comment at `conv_engine.v:110-117`: `img_rd_bank` was declared
but never driven, so it held its reset value 0 permanently. CONV2 therefore read
feature_buffer bank 0 (CONV1's stale pre-pool activations) instead of bank 1,
POOL1's actual output, regardless of `bank_sel`. CONV1 was unaffected because it
sources from image_buffer, not feature_buffer, which is exactly the observed
clean/broken split. Fixed by `assign img_rd_bank = bank_sel;` (combinational, not
registered at each of the three img_rd_en/img_rd_addr sites, which would recreate
a sync-drift bug between the three copies). Post-fix: `logs/0B_assert_check.log`
reports CONV2 0/1936, and Roadmap v3:133 cites the same.

### D-018: 2026-08-14, SUPERSEDED (the hand buffers were removed from the RTL and the flow builds the reset tree; none are left in the final netlist), the manual buffer trees were re-sized by the resizer; DESIGN_REPAIR_REMOVE_BUFFERS is not sizing protection

`RESET_TREE.md` and the STEP 7 comments in `mnist_cnn_top.v` document a
deliberately hand-sized reset tree (buf_16 for conv, buf_4 elsewhere) and a
3-way buf_16 split of conv_bank_sel, with `DESIGN_REPAIR_REMOVE_BUFFERS: false`
in config.json cited as the protection. That flag prevents DELETION only.

**Evidence**: `canonical_v6_rszcorners/53-odb-cellfrequencytables/mnist_cnn_top.def`,
10 of 12 instances re-sized:

| instance | RTL | DEF |
|---|---|---|
| u_rstbuf_axi | buf_4 | clkbuf_16 |
| u_rstbuf_bload | buf_4 | clkbuf_2 |
| u_rstbuf_conv | buf_16 | buf_8 |
| u_rstbuf_fc | buf_4 | buf_4 (unchanged) |
| u_rstbuf_featbuf | buf_4 | buf_1 |
| u_rstbuf_fsm | buf_4 | buf_4 (unchanged) |
| u_rstbuf_imgbuf | buf_4 | buf_1 |
| u_rstbuf_maxpool | buf_4 | clkbuf_1 |
| u_rstbuf_pooltot | buf_4 | buf_1 |
| u_cbsbuf_a | buf_16 | buf_1 |
| u_cbsbuf_b | buf_16 | clkbuf_16 |
| u_cbsbuf_c | buf_16 | buf_12 |

The intended conv > others drive ratio is INVERTED in silicon: u_rstbuf_conv is
buf_8 while u_rstbuf_axi is clkbuf_16. CTS-class cells (clkbuf_*) appear on three
reset nets. The domain split (9 separate nets) survived; the sizing did not.

**Two further defects visible in the same data.** (1) Placement spans ~900x700 um
(u_rstbuf_featbuf at 36.8,65.3 to u_rstbuf_bload at 946.2,598.4), so the
`rst_synced` net feeding all nine buffer INPUTS is itself long and unsplit: only
the output fanout was partitioned. (2) The three conv_bank_sel buffers sit in a
~90 um cluster (713-770 um in x) rather than near their three separate consumers,
which is close to one driver with triple fanout.

**Root cause.** `RESET_TREE.md`'s Honest limitation section already said the skew
was never constrained. The sharper statement: a documented intent with no SDC
constraint is not an instruction to the tool, and the DEF shows the tool acting
accordingly. `set_dont_touch` on all 12 instances added to `syn/constraints.sdc`;
status stayed open until the hand buffers left the RTL.

### D-019: 2026-08-14, SUPERSEDED (each SRAM is the PDK macro LEF, 455.3 x 446.46 um, set through MACROS in pnr/openlane/config_final_t1550.json), macro area density assumption is unsourced and ~6.8x optimistic

`scripts/gen_macro_lef.py:3` asserts "Density target 0.4 bits/um2 (OpenRAM sky130
reference range 0.3-0.5)". No citation exists in the repo. `grep -rni "openram"`
over non-archive, non-runs paths returns 6 hits in 2 files: that docstring, and
forward-looking roadmap text at `docs/plan/MNIST_ASIC_Roadmap_v3.md:634,639-641,663,892`.
`docs/MACRO_UNCERTAINTY.md` carries no density figure and states at :45-49 that the
gap was not closed.

**Measured against the PDK's own OpenRAM-generated macros**
(`.volare/.../sky130A/libs.ref/sky130_sram_macros/lef/`):

| macro | bits | area um2 | b/um2 |
|---|---|---|---|
| sky130_sram_1kbyte_1rw1r_8x1024_8 | 8192 | 203,273 | 0.0403 |
| sky130_sram_1kbyte_1rw1r_32x256_8 | 8192 | 190,713 | 0.0430 |
| sram_1rw1r_32_256_8_sky130 | 8192 | 167,999 | 0.0488 |
| sky130_sram_2kbyte_1rw1r_32x512_8 | 16384 | 284,538 | 0.0576 |

Measured range 0.040-0.058 b/um2. The assumed 0.39 (feature_buffer: 131,072 b in
580x580 um, `pnr/openlane/macro_views_v2/feature_buffer.lef:5`) is 6.8x denser than
the densest real macro on hand; the claimed 0.3-0.5 range does not overlap the
measured range at all. At 0.0576 b/um2, 131,072 bits needs 2,276,308 um2: a 1509 um
square against the 580 um reserved.

**Caveats, both optimistic, neither sufficient.** All four PDK macros are 1rw1r
dual-port; ours is single-port. Periphery amortizes at larger capacity (the 2 kbyte
part is 1.4x denser than the 1 kbyte parts), but no 16 kbyte sky130 macro is available
to bound where that trend stops. Neither closes 6.8x.

**Also.** `pnr/openram_configs/weight_rom_config.py` was never executed (its
`output_path` `pnr/openlane/weight_rom_macro` does not exist) and carries
`num_words = 53760` against the actual weight_rom depth of 14344.

**Status.** Superseded, see the heading. All three macro areas derive from this constant, so die area,
utilization, and every PPA figure downstream of the floorplan are affected. Closing
it requires either a real OpenRAM run (installed at ~/OpenRAM, never invoked) or an
explicit documented derating.

### D-020: 2026-08-19, CLOSED, the three macros contained no transistors; replaced with real PDK SRAM

Transcribed from commit `8320b76`, which carried the finding in its message and
never reached this file. Numbers below marked (c) are from that commit; (v) were
re-verified 2026-08-27 against `pnr/openlane/runs/grt_probe_03/final/metrics.json`
and `sky130_sram_1kbyte_1rw1r_8x1024_8.lef`.

**Finding.** A GDS layer dump of the three hand-generated macro abstracts returned
`{68 met1, 81 areaid, 235 prBoundary}` and nothing else: no diffusion, no poly,
no li1 (c). 644,900 um2, 21% of the die, storing nothing. On disk the files are
1,974 to 3,454 bytes (v). No `.lib` was supplied, so STA carried zero timing arcs
through any memory: the +4.2719 ns setup slack at max_ss described control logic
and I/O only (c).

**Substitution.**

| module | before | after |
|---|---|---|
| `image_buffer` | 130x130 um abstract | 1 x `sky130_sram_1kbyte_1rw1r_8x1024_8` |
| `feature_buffer` | 580x580 um abstract | 8 x same (bank0 x6, bank1 x2) + decode + delayed output mux |
| `weight_rom` | 540x540 um abstract | synthesised logic, 56,803 um2 measured (c) |

`weight_rom` as logic is the correct call, not a fallback: as SRAM it would need
~1.99 mm2 at 17.37 um2/bit (c). A ROM is a truth table, not storage. It is also
what puts the trained weights into the GDS: `$readmemh` is a simulation
construct and does not survive synthesis, so the abstracts were empty in the
literal sense that a fabricated die would have read undefined data.

**Cost.** Die 3.03 -> 4.84 mm2 (v: 2200x2200). Macro instance area 644,900 ->
1,829,460 um2 (v; the commit states 1,829,459). Instance count 99,668, of which
9 macros (v).

**Corners.** `STA_CORNERS` narrowed to the tt triplet. The PDK ships SRAM Liberty
at `TT_1p8V_25C` only; process corner selects the library while nom/min/max
select RC extraction, so all three declared corners are fully annotated. SS and FF
are out of scope, stated not hidden (c). The nine-corner figure the canonical line
reported was an artifact of not timing the macros at all.

**Verification with real memories in the path** (c): CONV1 0/5408, POOL1 0/1352
captured live at ST_POOL1->ST_CONV2, CONV2 0/1936, POOL2->FC1 0/400, FC1 0/32,
FC2 0/10, and 0 same-instance SRAM port collisions across 9 instances.

**Provenance caveat.** This entry and the commit message it transcribes were both
produced by AI sessions reading the same evidence. They are one reconstruction,
not two independent ones. The layer dump, the LEF dimensions and the metrics are
the primary sources; the interpretation is not corroborated.

### D-021: 2026-08-21, the commit subject overstates what the artifacts show

Commit `fcc0720` is titled "findings document, GRT_ADJUSTMENT root cause, four
hypotheses refuted". It has **no message body**, and the findings document it
names has never been located: it is not `docs/FINDINGS.md` (absent), and this
journal ended at D-019. What the commit actually contains, read 2026-08-27:

| file | content |
|---|---|
| `config.json.pregrt` / `.pregrt2` | differ in **one key**: `GRT_MACRO_EXTENSION` 0 -> 2 |
| `macro_placement_v2.cfg.grid30` | byte-identical to the failing pitch: 485.30 X / 476.46 Y |
| `fsm_controller.v`, `conv_engine.v` | three `lint_off UNUSEDSIGNAL` pragmas, nothing functional |

**`GRT_ADJUSTMENT` was never swept.** It is 0.05 in `.pregrt`, in `.pregrt2`, and
in the current config. Whatever root cause the subject line refers to is not in
these artifacts.

**`GRT_MACRO_EXTENSION` was tried at 2 and reverted.** The current config carries
0. That is a datapoint (the experiment ran and was rolled back), not a
conclusion, because no record states what it produced.

**`.grid30` is a snapshot of the arrangement under test, not an alternative to
it.** It preserves the 30 um channels, so it cannot be read as a spacing
experiment.

**Status.** The four refuted hypotheses are unrecoverable from the repository. A
commit subject is not a finding: it asserts a conclusion with no traceable
evidence, which is the failure mode D-015 documented for `PROVENANCE.md`.

### D-022: 2026-08-26, CLOSED (D-027), the sram line refuses global routing; the cause is macro spacing, not memory

**Symptom, four independent observations.**

| run | step | evidence |
|---|---|---|
| `sram_v11_grtadj` | 01 global routing | `[GRT-0118] Routing congestion too high` |
| `sram_v11_grt03_nodiode` | 01 global routing | same |
| `sram_v10_nodiode` | 04 detailed routing | 203,057 violations at the 3rd optimisation iteration |
| `grt_probe_03` | 01 global routing | 1753 antenna-violating nets / 3942 pins; 3,373,200 um estimated wirelength |

**Not a memory failure, and the distinction cost a wrong hypothesis.**
`sram_v10_nodiode`'s DRT log reports memory at 2697.42, 2697.42, 2697.34, 2702.52
and 2752.09 MB across 1h40m of iteration 3: flat, against a 5.79 GiB WSL cap
(`.wslconfig memory=6GB`, host 7.84 GiB physical, so the cap is not raisable).
The design was not approaching an OOM. It was failing to route. `sram_v8`'s
disappearance at step 44 (no `state_out.json`, no `error.log`, log ending
mid-iteration at 23:24:52 with `Completing 10% with 0 violations`) was initially
diagnosed as an OOM on that basis and the diagnosis was wrong; 10% of iteration 0
is not evidence of clean routing when a sibling run reaches 203,057 violations by
iteration 3. `sram_v8` remains unexplained.

**Mechanism.** `macro_placement_v2.cfg` used a pitch of 485.30 um in X and
476.46 um in Y. The SRAM is 455.3 x 446.46 (`sky130_sram_1kbyte_1rw1r_8x1024_8.lef`).
Channels were therefore **exactly 30.0 um on both axes**: the pitch was
constructed as macro + 30. `FP_MACRO_HORIZONTAL_HALO` and `FP_MACRO_VERTICAL_HALO`
are both 20, so two adjacent macros project 40 um of placement blockage into a
30 um channel: fully blocked, with 10 um of overlap. Every standard cell was
pushed outside the macro field, and every net reaching a macro pin had to cross
into a 30 um slot.

**Compounding, from the LEF.** `OBS` blocks met1 and met2 as full-area rectangles
(`0.62 0.62 454.68 445.84`) and met3 as a dense partial set; **met4 and met5 are
clear**, so over-macro routing exists on two layers only. Pins are on met3 (left
edge) and met4 (top and bottom edges), and met4 is also `FP_PDN_VERTICAL_LAYER`
at 40 um pitch and 3 um width, so power straps land across pin rows. Bottom-edge
pins sit at x = 64.6 to 128.9 with 5.44-6.8 um spacing. The DRT guide query
confirms the squeeze: li1 142,733 / met1 125,771 / met2 77,251 against met3
14,136 / met4 4,567 / met5 653. `GRT_MACRO_EXTENSION` was 0.

**Change applied 2026-08-26.** 3x3 arrangement, 700 um pitch, die unchanged at
2200 x 2200. X origins 149.96 / 850.12 / 1550.28 (rightmost extent 2005.58 < 2170
core); Y origins 149.60 / 848.64 / 1547.68 (top extent 1994.14). Channels
**244.86 um X, 252.58 um Y**. Rows 0-1 hold feature_buffer bank 0; row 2 holds
bank 1 plus image_buffer, matching the decode in `feature_buffer.v` which never
activates both banks on one instance.

**A proposal to convert `image_buffer` to a flop array was made and reversed.**
784 x 8 = 6,272 flops against 2,511 current sequential cells is a 3.5x clock-tree
sink increase, and macro count was never the variable. Spacing was.

**Status.** Closed by D-027. `GRT_MACRO_EXTENSION` stays at 0 so channel width is the only
variable under test. Whether 245 um clears GRT-0118 is unverified.

### D-023: 2026-08-27, the canonical line is retired, and three gates were found unwired

**Retirement.** Real sky130 SRAM is 455.3 x 446.46 um per 1 kB instance.
Substituting real parts into the canonical design needs 4,675,509 um2 against a
3,028,040 um2 die: **1.54x the whole chip**, a 7.25x understatement across the
three abstracts. No floorplan edit or re-run reconciles that. Repairing the
canonical line means becoming the sram line. `docs/RETIRED_CANONICAL.md` carries
the arithmetic and the list of figures that must not be quoted without it.

**Three gates existed in the repository and not in the flow.**

| gate | state found | state now |
|---|---|---|
| `scripts/preflight.py` | invoked once, in `scripts/run_sweep.sh:20`, and **failing**: it asserted `len(EXTRA_LEFS)==3` and required the `_bb.v` stubs, canonical-line policy against an sram config | rewritten for the sram invariant, wired into `run_track1.sh` |
| `scripts/flow_guard.py` | invoked **nowhere** | `--check-keys` wired into `run_track1.sh`; `DUAL_SOURCE` pnr target changed `_bb.v` -> `.v` |
| `scripts/sdc_assert.tcl` | **never sourced.** `docs/artifacts/03_constraint_audit.md` presents `assert_nonempty` as what makes the dead-exception bug unable to recur | sourced from `syn/constraints.sdc`, four calls |

`RSZ_DONT_TOUCH_LIST` was **null in every run on disk**, while the SDC stated the
protection had been "moved to RSZ_DONT_TOUCH_LIST in pnr/openlane/config.json".
It existed in neither place, which is the direct explanation for D-018's 10 of 12
resized buffers. Now populated with 11 instances.

**D-013 inverted.** See the amendment at that entry. `canonical_v5_iodelay` and
`canonical_v6_rszcorners` both died at `72-checker-holdviolations` with no
`state_out.json`; `steps=75` in a run listing means directories were created
through 75, not that steps completed, and `final=n metrics=n` is the corroborating
signal. `error.log` absence is **not** reliable evidence against a checker
failure: that inference was made and was wrong.

**D-B5's mechanism refuted.** The register attributes 1,038 slew violations to the
macro LEF lacking `CAPACITANCE`. The LEF indeed has none (`grep -c` returns 0), but
`sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib` carries 14 `capacitance`
entries plus real `timing()` groups: `setup_rising` on `din0[7:0]`, `non_unate`
on `dout0[7:0]`, both related to `clk0`. STA and the resizer read Liberty. The
slew cause is unknown and the stated one is wrong. `ANTENNAGATEAREA` is genuinely
absent from the LEF and Liberty does not supply it, so the antenna checker has no
gate area for 405 macro input pins: that gap stands.

**Reset tree bounded (D-D2, and the mechanism behind `RESET_TREE.md`'s "never
constrained or measured").** `set_false_path -from [get_ports rst]` removes
recovery and removal arcs on all 2,511 flops; the false path is correct for the
asynchronous assert but also untimed the synchronous deassert through the buffer
tree. `set_max_delay 2.0` now runs from `[get_nets rst_synced]` to the eight
`u_rstbuf_*/A` pins. Endpoints were chosen from the synthesised netlist:
explicitly-instantiated cells keep their RTL names verbatim under
`SYNTH_HIERARCHY_MODE=flatten` + `SYNTH_AUTONAME=false`, while the synchroniser
flop is `_40325_`: auto-generated, unstable, and never to be referenced. 2.0 ns
is a bound, not a derived requirement.

**RTL freeze, verified.** `bias_rom` registered (was `always @(*)` with an unused
`clk`: the only zero-latency memory in the design and unmappable to any
synchronous macro), `addr` narrowed 8 -> 7, `BIAS_HEX_DIR` now actually used, and
the bias preloader extended 5 -> 6 states to absorb the extra cycle. Also removed:
`u_rstbuf_featbuf` (drove only `wire rst_unused`), `pool_last_ch` (read-side
pooling termination, never read: `DESIGN_SUMMARY §6.3` misnamed it
`pool_all_done` at `:223`), two unreachable `SUB_WRITE4` arms, and the file-wide
`SYNCASYNCNET` suppression at `mnist_cnn_top.v:1`. That last one mattered: with
the check scoped to the `rst_sync` instantiation and live everywhere else, it
**reports nothing**: the suppression was hiding a clean result in the one file
containing the async reset distribution.

**Regression.** 497/500, mismatches `[(340,5,3), (449,3,5), (460,5,9)]`,
byte-identical to `docs/evidence/regression_500_postfix_2026-08-12.log:1021` and,
per D-016, identical to the golden model image for image. The three failures are
quantisation losses the fixed-point reference reproduces exactly, not RTL defects.
`docs/evidence/regression_500_postfix_2026-08-12.log` (corrected 2026-09-06: the previously cited `regression_497of500_2026-08-27.xml` contains four failures and no result; renamed to `regression_TERMINATED_2026-08-27.xml`).

**Open measurement discrepancy.** `results.xml` reports `sim_time_ns` 1,675,800,090
for 500 images = 3,351,600 ns each. The testbench clocks at **10 ns**
(`Clock(dut.clk, 10, units="ns")`) while the SDC and config specify 30 ns, so that
is 335,160 cycles per image: a **fifth** figure alongside 328,650 (`sim/top_results.json`, 2026-08-11, pre-SRAM) /
354,951 (`docs/PROVENANCE.md`, no surviving run) / 361,280 / 444,023 (`sim_top/test_top.py:10`, RETIRED harness, 30 ns clock), and near but not equal to the first. The
`ctrl_start`->`done` count is 65,773, identical on every image. Neither number has
a documented measurement boundary. Resolved 2026-09-25 in D-031.

### D-024: 2026-08-27, three PDK parameters overridden with no recorded justification

| parameter | PDK default | config.json | recorded reason |
|---|---|---|---|
| `FP_TAPCELL_DIST` | 13 (`$PDK/libs.tech/openlane/config.tcl:79`) | **7** | none |
| `FP_MACRO_HORIZONTAL_HALO` | 10 (OpenLane `TapEndcapInsertion` var default) | **20** | none |
| `FP_MACRO_VERTICAL_HALO` | 10 (same) | **20** | none |

All three bear directly on the congestion failure under investigation in D-022.
`FP_TAPCELL_DIST` at 7 rather than 13 produced 63,928 tap cells: **62% of all
103,649 instances** in `RUN_2026-08-27_13-18-13`: every one of them tying to
met1 power rails, on the layer that reached 80.34% usage and carried 101,478 of
301,158 total overflow. The halos at 20 project 40 um of placement blockage
between adjacent macros rather than 20.

None appears in this journal, in `syn/constraints.sdc`'s comments, or in any
document under `docs/`. They were set at some point and carried through every
run since.

**Class.** This is the third instance in this project of an explicit value with
nothing behind it: `RSZ_DONT_TOUCH_LIST` was `null` in every run while the SDC
stated the protection had been moved there (D-023); `scripts/sdc_assert.tcl` was
presented in `docs/artifacts/03_constraint_audit.md` as the gate preventing
recurrence of the dead-exception bug and was never sourced (D-023); and these
three overrides look deliberate precisely because they are explicit.

**Status.** Recorded, not changed. `FP_TAPCELL_DIST` stays at 7 for now so that
the congestion investigation keeps one variable at a time. Whether tap cells
consume incremental met1 routing resource, or only the power rails that exist at
0.48 um per row regardless, is unresolved: the rails are already counted in the
structural derate, so the taps may cost nothing beyond their pin geometry.

### D-025: 2026-08-27, the die-shrink hypothesis is refuted by arithmetic, and the comparison that motivated it was invalid

**The model.** met1 original resource scales with die area; structural derate is
macro blockage plus PDN rails and adjustment (~16.6%):

    met1_capacity(A) = 0.419 x (0.834*A - M)

At A = 4,840,000 um2 and M = 1,829,547 this predicts 924,738 against a measured
925,718: 0.1%.

**Applied.** M is fixed by macro count. Demand scales as sqrt(placeable area);
capacity scales as (0.834A - M), which collapses faster.

| die | macro % | met1 capacity | placeable | predicted demand | usage |
|---|---|---|---|---|---|
| 2200^2 | 37.8% | 925,718 | 2,671,653 | 533,313 | 58% |
| 1800^2 | 56.5% | 365,625 | 1,183,653 | 354,974 | 97% |
| 1700^2 | 63.3% | 243,319 | 858,153 | 302,388 | **124%** |

Shrinking to 1700 cuts demand 43% and capacity 74%. The run was not made.

**The invalid comparison.** The dispersion hypothesis rested on 356 um/cell in
this run against 37 um/cell in `canonical_v4_restore`, attributed to placement
density. Densities were 12.3% and 16.1%: nearly the same. The real difference is
that canonical's macros were the hand-drawn abstracts of D-020, whose GDS
contained `{68 met1, 81 areaid, 235 prBoundary}` and whose LEF blocked
essentially nothing. Real SRAM blocks met1 and met2 as full-area rectangles and
met3 densely across 37.8% of the die. The 9.6x wirelength gap is **macro
opacity**, not dispersion. That comparison was used three times before it was
checked.

**Caveat on the refutation.** GRT failed with 301,158 overflow at 68.6% *average*
usage and per-GCell maxima of 81 H / 141 V. The failure is local. Global capacity
arithmetic correctly rules out the die shrink, which makes global capacity worse,
but it does not establish that reducing M fixes local hotspots.

### D-026: 2026-08-27, feature_buffer is already at minimum macro count; D-F7 as stated is wrong

The Master Register's D-F7 reads "feature_buffer 16 KB, peak live 5,408 B -> 33%
used, macro could halve." The 33% is computed against 16,384 bytes across both
banks. **The banks are not fungible.**

From `rtl/memory/feature_buffer.v`: bank0 holds CONV1 output at 26x26x8 = 5,408
entries; bank1 holds POOL1 output at 13x13x8 = 1,352. The header records that
read and write always target opposite banks in every FSM state, so port 0 and
port 1 never contend on one instance. Minimum instances are therefore
ceil(5408/1024) = 6 for bank0 and ceil(1352/1024) = 2 for bank1: **8, plus
image_buffer = 9, which is the current count.**

**The `0x1FFF` sentinel is not the obstacle.** `act_wr_addr <= 13'h1FFF` is set at
ST_LOAD and at both CONV entries; the write path pre-increments before the first
real write, so 0x1FFF+1 wraps to 0. At 12 bits, 0xFFF+1 wraps identically. What
broke when depth went to 4096 at commit `8e107cd` was **capacity**: 4096 < 5,408,
so the last 1,312 CONV1 entries overwrote the first 1,312 and POOL1 read
corrupted data. Unrelated to the sentinel.

**What could reduce M**, none of them config changes:
1. `sky130_sram_2kbyte_1rw1r_32x512_8`: 0.0576 b/um2 vs 0.0403, 43% denser per
   bit. 6,760 bytes fits in 4 instances, M -> 1,138,152 um2 (-38%). Requires a
   4:1 byte mux on read and `wmask` byte-enables on write; the current wrapper
   ties `wmask0` to 1'b1 and the datapath is 8-bit.
2. Fused conv-pool: only 2 rows of 26x8 = 416 bytes need be live. Significant FSM
   restructure to a datapath verified at 497/500.
3. Accept 9 macros and attack demand rather than capacity.

### D-027: 2026-08-29, CLOSED, perimeter macro arrangement takes GRT overflow from 301,158 to zero

**Result.** `RUN_2026-08-29_00-51-54`, step 38:

| layer | 3x3 usage | perimeter usage | 3x3 overflow | perimeter overflow |
|---|---|---|---|---|
| met1 | 80.34% | **28.52%** | 101,478 | **0** |
| met2 | 70.78% | **31.15%** | 69,758 | **0** |
| met3 | 46.57% | 24.82% | 35,078 | **0** |
| met4 | 41.55% | 23.72% | 16,768 | **0** |
| met5 | 39.36% | 21.01% | 5,678 | **0** |
| total | 68.60% | **28.00%** | **301,158** | **0** |

Max H and Max V are 0 on every layer -- no GCell anywhere exceeds capacity.
Estimated wirelength 12,234,824 -> **6,102,953 um**. `li1` demand, which was an
unexplained 72,398 against zero capacity in the 3x3 run, is now 0.

**Capacity did not change; demand did.** met1 derated capacity moved 925,718 ->
914,381, under 2% -- same die, same 9 macros, same 63,928 tap cells, same
`GRT_ADJUSTMENT` 0.05. met1 demand moved 533,313 -> 260,736. The entire
difference is where the macros sit.

**Mechanism.** The SRAM LEF blocks met1 and met2 as full-area rectangles
(`RECT 0.62 0.62 454.68 445.84`) and met3 densely. A 3x3 grid therefore
partitions the die into four cell regions joined only by two vertical and two
horizontal corridors, and every net whose endpoints straddle a macro column must
funnel through one. Moving the macros to the die edges -- 3 bottom, 3 top, 2
left, 1 right -- leaves a single contiguous 1188 x 1203 um interior with no
macro inside it and no forced crossings.

**How it was found.** By parsing `after_grt.guide` from the failing run into
per-200um-bucket met1/met2 segment density. All fifteen densest buckets fell in
the four channels; the top three were channel intersections at (600,1400),
(600,1200) and (1400,1200). Nothing in the cell field away from channels. GRT
reports totals and the GUI shows a heatmap you cannot diff -- the guide file is
routed geometry and parses in seconds.

**Nine hypotheses were refuted before this one.** WSL memory ceiling (peak RSS
937 MiB against 5.79 GiB); channel width 30 -> 245 um (met3/met4/met5 were the
least loaded layers); met5 saturation (39.36%, least loaded of all); hold-repair
netlist bloat (3,900 buffers, essentially no dlygate); feature_buffer broadcast
nets (~112,000 um of 12.2M); cell dispersion and the die shrink to 1700 um
(capacity falls faster than demand -- D-025); macro-count reduction via D-F7
(feature_buffer is already at minimum instance count -- D-026); and post-GRT
design repair (the run died at stage 38, two steps before the stage 40 repair it
was meant to test).

**Detailed routing is a separate, unsolved problem.** DRT reports 270,834
violations at iteration 4 of a possible 64, converging at ~3% per iteration with
iteration 2 regressing -- against `canonical_v4_restore`'s 32,882 -> 0 in eight.
89% of violations are **shorts**: 155,663 on met1, 74,085 on met2, 12,298 on
met3. Not spacing, not min-area.

The pin access report names the cause:

    #macroGenAp            = 389
    #macroValidPlanarAp    = 389
    #macroValidViaAp       = 0
    #stdCellValidPlanarAp  = 181   (of 27,597 generated)

**Zero valid via access points on all 389 macro pins.** The router cannot drop a
via onto any SRAM pin; every one must be reached planar, in-layer, on met3 (left
edge) or met4 (top and bottom). This is consistent with the LEF shipping neither
`CAPACITANCE` nor `ANTENNAGATEAREA` -- `grep -c` returns 0 for both on
`sky130_sram_1kbyte_1rw1r_8x1024_8.lef`. It is a property of a PDK part, not of
this design.

**Status.** Global routing: CLOSED, zero overflow. Detailed routing: open then, route DRC 0 on the final layout;
bounded to macro pin access, not congestion. Evidence:
`docs/evidence/grt_zero_overflow_perimeter.txt`,
`docs/evidence/macro_placement_perimeter_PASSING.cfg`.

## D-028: nine-macro DRT run to deliberate stop, 2026-09-14/15

Resumed OpenROAD.DetailedRouting from
pnr/openlane/runs/sram_v8/42-openroad-resizertimingpostgrt/mnist_cnn_top.odb
(9 macros; GRT 0 overflow, 28.38% usage, 6,167,247 um, at GRT_ADJUSTMENT 0.05).
Run tag drt_resume_2026-09-14_1224. Detached via setsid, no controlling terminal.

Started           2026-09-14 12:24
Stopped           2026-09-15T00:32:52+05:30, SIGTERM to the OpenLane parent, rc=143
Elapsed           10 h 13 m 47 s
Iterations        6 started (0th through 5th); iteration 4 completed
DRT_OPT_ITERS     64 configured, 5 consumed

Highest observed  301,045   (60% of an early iteration)
Iter 4 entry      272,855
Iter 4 complete   264,654   [INFO DRT-0199] Number of violations = 264654.
Iter 5 progress   264,654 -> 263,536 -> 262,705 -> 261,808 (80%)
Terminal          261,808
Total reduction   39,237 from peak (13.0%)
Per-iteration     iter 4: -8,201 (-3.0%)
                  iter 5: -2,846 across 80% of the pass
Final log line    "Completing 80% with 261808 violations."
                  "elapsed time = 01:58:02, memory = 3559.44 (MB)."

Memory            3.55-3.76 GB RSS throughout; swap 0 at every 30 s sample;
                  RSS released at each iteration boundary
Termination       deliberate. No error, no exception, no OOM in kern.log.

state_out.json        not written
or_metrics_out.json   not written
Run directory and log preserved.

Prior nine-macro DRT attempts, all truncated, none completing an iteration:
  sram_v9_drt       296,362 (DRT-0199 printed, died in 3rd iteration)
  sram_v10_nodiode  203,057 at 60%
  sram_v6, sram_v8  0 at 10% of 0th iteration
  drt2_final        stopped at DRT-0187, no count
  RUN_2026-08-29_00-51-54  no log written

## D-029: tap cell density is a metric-reporting problem, not a routability one

FP_TAPCELL_DIST in pnr/openlane/config.json is 7. The sky130A default is 13
(sky130A/libs.tech/openlane/config.tcl:79). 7 is 1.86x tighter: 14 um effective
tap period against 26 um.

sky130_fd_sc_hd__tapvpwrvgnd_1: CLASS CORE WELLTAP, SIZE 0.460 BY 2.720
= 1.2512 um^2. Its only pins are VPWR and VGND.

63,928 tap cells against 34,902 non-tap standard cells: 64.7% of the instance
count, 79,986 um^2, 1.75% of core area.

Because the cell has no signal pins, it contributes zero demand to the signal
routing graph. Tap density is therefore refuted as a cause of the routing
congestion. It is kept in the floorplan sweep as configuration 2 for two
reasons: it is a cheap control, and 64.7% of the instance count being tap cells
distorts every per-instance metric reported by this project. No routability
benefit is expected from changing it.

Latch-up spacing requirement: UNKNOWN. Not asserted. The KLayout sign-off deck
contains 248 rules and none of them is a tap-spacing rule:
  grep -rin "latchup\|latch_up\|tap.*spacing" $PDK_ROOT/sky130A/libs.tech/klayout/
No spacing number is claimed anywhere in this project on the basis of 7 vs 13.

## D-031: 2026-09-25, "cycle=65773" is a poll count; one image is 335,160 clocks (renumbered 2026-09-26 from a second D-028)

The 500-image regression prints `cycle=65773` for every image. It counts iterations of the status-poll loop in `tb/test_top/test_real_mnist.py` (lines 74 to 82), not clocks. Each iteration waits one edge and then calls `axi_read`, which takes 4 more edges because `s_arready` is registered and toggles (`rtl/axi/axi_lite_slave.v:90`). One poll is 5 clocks; one `axi_write` is 4.

Per image: reset 10, pixel load 6,272 (784 pixels, 2 writes each), start write 4, polls 328,870 (65,774 x 5), result read 4. The total, 335,160 clocks, equals the 3,351,600 ns image spacing at the 10 ns testbench clock with nothing left over. ctrl_start to done is 328,870 clocks, to within one 5-clock poll.

Weight reads per image, from a scratch sim that logged every weight_rom address: each conv1 weight is read 676 times, each conv2 weight 121 times, fc1 and fc2 weights once; 201,184 reads, 61% of the compute clocks. conv_engine reloads its 36 weights at every output position: 5,224 preloads x 38 clocks = 198,512 clocks, 60%. The older figures in the discrepancy note (328,650, 354,951, 361,280, 444,023) come from earlier RTL or retired harnesses and are not reconciled here.

Evidence: docs/evidence/cycle_budget_weight_reads_2026-09-25.txt

## D-030: detailed routing failed because the weight ROM was in logic, 2026-09-26

Symptom. The nine-macro design never finished detailed routing (D-028). Its global route already failed: the 5-iteration probe of fp_base_707e3eb left 35,759 overflow, 19,265 of it on met2 (docs/evidence/grt_probe_fp_base_2026-09-25/).

Hypothesis. The 14,344-byte weight ROM, synthesized into logic, spread wires across the die, and no floorplan or density setting could absorb them.

Experiments.
1. Density on the nine-macro netlist cb9a875a at die 2,200 (docs/evidence/sweep_9macro_density_2026-09-25/sweep1_d63dda5.log): overflow 35,567 at density 62, 48,352 at 55, 32,216 at 40. The best point cut overflow by 9.4%, and routing demand stayed between 878,271 and 904,489.
2. Nine against eleven macros on the same 2,600 um die (docs/evidence/floorplan_2026-09-26/guide_density_9_vs_11_macros_die2600.json): moving the weights from ROM logic into two SRAM banks cut the mean routing demand per 50 um bin from 70.6 to 22.8, a 67.7% drop, and the routed nets from 34,025 to 24,797.
3. The eleven-macro netlist 027c3a48 (22,929 cells, against 30,056) at die 2,200, 2,300 and 2,400 (docs/evidence/floorplan_2026-09-26/src/sweep5_chain.log): overflow 0 at every size, and demand 183,820 at 2,200, 79.1% below the nine-macro control's 878,271 on the same die.

Root cause. The ROM logic, not the placement. Density moved overflow by 9.4% at best; removing the ROM removed four fifths of the demand and all of the overflow.

Fix and measured result. Weights in SRAM (DEC-02) and the 2,200 ring floorplan (docs/evidence/floorplan_2026-09-26/decision_die2200.md). Detailed routing of drt_a068e00: 14,684 violations at iteration 0, 0 at iteration 5, 21.8 min, 0 errors (docs/evidence/detailed_route_drt_a068e00/summary.txt).

Still open. Nets over 1,100 um are 6.75% of demand on the winner's placement, under the 15% exit (docs/evidence/phase_gate_2026-09-26/gate_p3_output.txt). The routed antenna count is 26 nets, and max slew on the SRAM address pins is a signoff item (docs/evidence/floorplan_2026-09-26/sram_slew_open_issue.md).

## D-032: pre-route RC missed 246 post-route slew violations, 2026-09-27

Symptom: run so_2064a48 finished with 246 slew violations at the 0.75 ns SDC limit after routing, none of which the pre-route checks had reported. First suspicion was the resizer margin. Measurement on the routed DEF against the RCX SPEF showed the estimate itself was wrong: tech-LEF wire capacitance (area plus substrate edge, no coupling) was low by a median factor of 2.01 over 1,000 random nets (p10 1.69, p90 2.23, the same on every layer), and the pre-route resistance averaged met1 to met5 although these nets run 60% on met1/met2 (long-net wire R 1.14 times the per-layer LEF value). OpenLane 2.3.10 has no config variable for layer RC, but set_rc.tcl reads LAYERS_RC and VIAS_RC from the environment. Fix: pnr/openlane/rc_calibration.env (LEF capacitance x 2.01, wire resistance x 1.14, LEF via resistances), loaded before every run. Run 8 at nom_tt has no slew violation outside the 220 SRAM address pins. Record: LIM-19.

## D-033: clock fanout violations came from cluster diameter, not cluster size, 2026-09-28

Symptom: after the clock source fix, 11 clock branch nets were over the fanout limit of 14 at CTS, worst 23. The obvious knob, sink clustering size, did nothing: size 16 against 12 gave 384 against 385 clusters. The binding limit was the 50 um default maximum cluster diameter. Diameter 100 cut clusters to 234 and branch violators to 0; diameter 150 pushed SRAM clock-pin slew above 0.75 ns. At diameter 100 with size 14 every leaf net carried 14 sinks plus one CTS dummy load, so size is 13. At CTS-stage STA: 0 fanout, 0 clock slew over 0.75 ns, skew 0.769 ns (was 1.021), 285 clock buffers (was 413). Evidence: docs/evidence/cts_clustering_2026-09-28/summary.txt. Record: LIM-21.

## D-034: post-route antenna repair needed saved guides and a power reconnect, 2026-09-28

Symptom: run so_9cb842f ended with 47 antenna nets. The flow repairs antennas at global routing, and detailed routing then changes the wires; OpenLane 2.3.10 has no post-route antenna step. A post-route ECO in OpenROAD (detailed_route, repair_antennas -iterations 1 -ratio_margin 25, detailed_route again) failed twice before it worked. Without -save_guide_updates the second route stops with DRT-0218 on stale global-route guides. After the fix, repair_antennas left the 4 power pins of every new diode unconnected (456 floating pins), so global_connect must follow each repair. Result: antenna nets 47, 1, 0 over two passes, route DRC 0 after each, diodes 423 to 537; signoff chain so_9cb842f_eco2 with LVS, XOR, KLayout DRC and route DRC 0, setup/hold +10.198 / +0.575 ns against run 7's +10.194 / +0.575. A post-route buffer split for 3 fanout nets stopped at the same DRT-0218, so fanout was fixed at the source in the next run (PnR max fanout 12). Evidence: docs/evidence/antenna_eco_run7_2026-09-28/. Record: LIM-22.

## D-035: the "ss setup -30.872 ns" was a stale pre-placement number, 2026-09-28

Symptom: mid-flow metrics of run 8 showed setup worst slack -30.872 ns at nom_ss, which read as a slow corner failing by 30 ns. Source: the value is written by the pre-PnR STA step (so_3660582 step 12, state_out.json: nom_tt -12.756, nom_ss -30.872, nom_ff +0.946 ns), on the unbuffered synthesis netlist. Mid-PnR STA steps load only the default corner, so every later step carries the ss and ff values unchanged. The post-PnR STA, which loads all corners, reports nom_ss setup +1.618 ns. Rule since then: mid-PnR ss and ff metrics are never quoted. The negative pre-placement numbers themselves come from unbuffered high-fanout nets (u_fsm.state[3] drives 1,110 loads in the synthesis netlist; docs/evidence/n3_n5_n7_hold_2026-09-29).

## D-036: the SDC derate left clock-tree and wire variation out, 2026-09-29

Symptom: none in the reports; found by auditing the SDC line by line. The SDC applied set_timing_derate -cell_delay -data (5%), which derates data-path cells only. OpenLane's own base.sdc derates clock and data paths, cells and nets. No reason for the narrower form was recorded. Measurement before any change: run 8's final database re-timed at all 9 corners with a standalone OpenSTA setup that first reproduced the flow's numbers to 0.001 ns (9 of 9 corners), then with the full derate. Worst setup 1.134 to 0.970 ns (max_ss), worst hold 0.657 to 0.562 ns (min_ff), TNS 0 at every corner. Fix: full derate in both SDCs from run 10. Evidence: docs/evidence/sdc_derate_n2_2026-09-29.

## D-037: 22% of standard-cell area was hold buffers from one global margin, 2026-09-29

Symptom: 11,722 repair buffers in run 8; 8,543 of them hold buffers, 85,528 um2, 21.9% of standard-cell area. 2,066 were inserted at the CTS-stage repair and 6,477 at the global-route repair, where GRT_RESIZER_HOLD_SLACK_MARGIN was 0.8 ns against an OpenLane default of 0.05. First hypothesis (mine): 0.8 stood in for the fast corner that was not analysed then. Wrong: commit c6e2163 set it for 27 input-port hold violations (worst -0.466 ns at max_tt in so_6cb33c4), when hold repair did not cover max_tt. Since run 8 hold repair runs at max_ss, max_tt, nom_tt and min_ff; run 8's input-port hold worst is +0.821 ns with 44 hold cells on input paths. Fix: margin 0.2 ns in run 10 (2.5 times the measured global-route to RCX hold shift of 0.076 ns at tt; OCV is now in the SDC). Evidence: docs/evidence/n3_n5_n7_hold_2026-09-29/hold_and_fanout_rootcause.txt.

## D-038: the antenna checker could not see 290 nets into the SRAMs, 2026-09-29

Symptom: the flow's warnings say the SRAM LEF has 34 input pins without antenna gate information. The checker divides metal area by gate area, so a net whose only gates are SRAM pins is skipped. My first count (80 nets, 1 with a diode) was wrong: the netlist writes SRAM bus pins as concatenations and I counted each as one net. Corrected count on run 8: 290 of 328 SRAM-input nets have no standard-cell gate and no diode. Gate area behind each SRAM input was traced through the macro SPICE: 0.600 um2 for data, address and control, 0.222 um2 for clocks, no internal diodes. With those areas annotated on the SRAM master through OpenDB, check_antennas still counts 64 violating nets, the same as the flow; a positive control shows the longest SRAM-only net going from unchecked to checked at a side-area ratio of 177 against 3,872 allowed. The annotation is now part of the post-route antenna script. Evidence: docs/evidence/sram_antenna_2026-09-29.

## D-039: a larger slew margin moved violations instead of removing them, 2026-09-29

Symptom: run 8 had 10 / 2 / 2 non-SRAM slew violations at max / nom / min ss. Raising the resizer slew margins from 5/10 to 20/20 (LIM-24) gave 5 / 8 / 5 in run 9: fewer at max_ss, more at the other two. The violators were 2 nets across all ss corners, driven by weak multi-input cells (nor4_1 at 0.822 ns, a2111oi_1 at 0.750 ns) with 2 to 3 loads each: they met the pre-route target and crossed 0.75 ns after detailed routing, where no repair runs. Run 9 also had one fanout net at 17 (12 logic loads plus 5 antenna diodes). Fix for run 10: PnR-only max transition 0.6 ns and max fanout 10, signoff limits unchanged at 0.75 ns and 16. Both slews are inside the Liberty's 1.5 ns limit, so timing numbers were valid either way. Evidence: docs/evidence/signoff_run9_2026-09-29.

## D-040: closed in D-042: reported IR drop assumes an ideal supply on every top strap, 2026-09-29

Symptom: run 8 reports worst-case IR drop 0.164 mV (0.01%) on VDD at nom_tt for a design drawing about 23 mW. OpenLane's irdrop.tcl runs with VSRC_LOC_FILES unset, so OpenROAD places voltage sources across the top power layer, as if a chip-level grid fed every strap; it uses the nominal SPEF and default switching activity. The number is valid only for that assumption. Open: repeat on run 10 with sources only at the core edge, and with electromigration enabled (the tech LEF has DC and AC current-density limits; analyze_power_grid has -enable_em).

## D-041: the post-route ECO needed two passes and a workaround for a swapMaster crash, 2026-09-30

Symptom: run 10 (so_ef854d9) ended with 41 antenna nets and 50 pins. OpenLane 2.3.10 has no post-route antenna step (D-034). First ECO: 3 slow-corner slew drivers upsized to x2 plus the antenna repair; antenna went 41 to 1 to 0 with 546 diodes and all signoff checks clean (chain so_ef854d9_eco, kept as the fallback). A margin analysis followed: standalone OpenSTA on both final databases at the 3 ss RC corners reproduced the flow exactly. Second (margin) ECO: 22 swaps, antenna 2 to 0 in two loops, 547 diodes. Tool problem found on the way: in OpenROAD ad808fd, swapMaster crashes unless Liberty is read before read_db, and it crashes in the incremental global-route callback, so the script legalizes the swapped cells and runs a full global route (14 s) instead. Result (so_ef854d9_eco2): route DRC, KLayout DRC, hybrid Magic DRC, LVS and XOR 0; antenna 0 nets; worst setup +1.446 ns (max_ss), worst hold +0.089 ns (max_ff), TNS 0 at 9 corners with full OCV derate; 0 standard-cell slew, cap or fanout violations; 58,624 instances (+102, the added diodes); wire length +2.76 %; power 22.813 mW against 22.768 mW. Evidence: docs/evidence/signoff_run10_eco_2026-09-30 (scripts/eco at fd2af44).

## D-042: D-040 closed: IR drop re-measured with two supply models, 2026-09-30

Symptom: D-040. The flow's IR figure (0.162 mV at nom_tt on the signoff database) assumes a voltage source on every top strap. Re-measured with PDNSim on the signoff database at the ff_n40C_1v95 corner, 1.95 V, under two source models: sources on the met5 straps at a 12-track pitch (STRAPS), and sources only at both ends of each of the 53 met5 straps (edge-fed, 106 per net), which is the pessimistic case for a block fed from its boundary. Budget 90 mV (5 % of 1.8 V). STRAPS: worst 0.150 mV. Edge-fed: worst 0.773 mV on VDD and 0.767 mV on VSS (0.86 % of the budget), at the die centre, the point farthest from the strap ends. Check by hand: 22.813 mW at 1.95 V is about 11.7 mA, about 0.22 mA per strap, which fits a sub-millivolt drop. EM on the same runs: wires at most 2.57 % of the tech-LEF limit; vias at most 15.85 % if every via is a single cut. Not covered: switching activity (vectorless), dynamic drop, SRAM current at 1.95 V from TT tables (LIM-01). Evidence: docs/evidence/ir_em_eco2_2026-09-30.

## D-043: gate-level runs stopped because Windows went to sleep, not because the netlist hung, 2026-10-01

Symptom: an earlier gate-level run of image 0 on the signoff netlist stopped partway, with a START line and no END line. The same netlist and test, rerun, finished with exit status 0 after 971 s wall and 3,506,340 ns simulated, with simulated time rising steadily to the end: the netlist does not hang (docs/evidence/gls_1img_eco2_2026-09-30). The logs of that first run do not record why it stopped. The cause was seen on the next stop: on 2026-10-01 at 00:56:56 Windows suspended mid-run (event 187, Application API) and stopped a multi-day gate-level simulation. Fix: scripts/run. run_guarded.sh refuses to launch unless Windows reports AC power and the AC lid action is do-nothing, and holds the machine awake for the run's life; power_watch.sh stops each shard at its next finished image when AC is lost or charge is low, so the run resumes from its result files without losing an image. Limit: an explicit sleep request still suspends the machine. Evidence: scripts/run/README.md (ea301e6).

## D-044: two wrong readings of the gate-level results, 2026-10-01

Symptom 1: the one-image run's SRAM read trace differed from the RTL trace in one line at 3,506,211 ns, and the first write-up read it as RTL reading weight bank 0 and the netlist bank 1. Wrong: both raw logs contain both bank reads at that time, and in each log one of the two lines is cut off and merged with cocotb's end-of-image message (netlist log line 797,889, RTL log line 797,890). Both simulations read both banks at address 199; the traces are equal, 797,895 lines each. Symptom 2: the 48-image gate-level subset was checked against the Python golden model only, while the claim to make is netlist equals RTL. The RTL digits for the same images come from the 500-image RTL regression regression_500_d4b43f6.log; rtl/ is unchanged from 1316691 to ef854d9, the RTL of the signed-off netlist. 48 of 48 equal, including 3, 5 and 9 on images 340, 449 and 460, which the golden model itself gets wrong (D-003). Both corrections are new evidence; the original files are kept. Evidence: docs/evidence/gls_rtl_crosscheck_2026-10-01 (efb8323), docs/evidence/gls_subset48_eco2_2026-10-01.

## D-045: "zero delay" was the wrong name for the gate-level cell models, 2026-10-02

Symptom: the gate-level evidence called the runs zero delay. tb/test_top/Makefile.gls compiles the cell models with -DFUNCTIONAL -DUNIT_DELAY=#1. In sky130_fd_sc_hd.v (open_pdks 0fe599b2) UNIT_DELAY appears 116 times, all on sequential primitives (90 udp_dff, 26 udp_dlatch), timescale 1 ns. So combinational cells switch at zero delay and flip-flop and latch outputs change 1 ns after their edge, against a 10 ns testbench clock, with no SDF. The results stand: 48 of 48 images equal to RTL. A real-delay (SDF) gate-level run is still to do. Evidence: docs/evidence/gls_cell_models_2026-10-02 (e57fd62).

## D-046: a flat SPICE run of the whole SRAM macro does not fit on this laptop, 2026-10-01

Symptom: the SRAM ships only a TT Liberty file (LIM-01), so the plan was to measure SS and FF arcs in SPICE. ngspice-36 on the macro's PDK netlist (14,076 lines, 9,457 subcircuit instances, flattened), tt, 1.8 V, .tran 5p 45n, three saved vectors, under a 3,000,000 kB address-space cap: it ran 11,887 s and stopped with "malloc: Internal Error: can't allocate 6627 bytes", with no measurement. Resident memory grew from about 669 MB at 2 min to 2,980,588 kB, growing with simulated time although only three vectors were saved. Found afterwards in the deck: .tran 5p caps the time step at 5 ps over the whole run, two write cycles precede the read, and the .meas edge counts would likely not have triggered even on a finished run. Next deck: edge counts that match the clock, a larger step, stored data by .ic, a single read, and a cost probe before any full run. Evidence: docs/evidence/sram_spice_feasibility_2026-10-01 (b7e1229).

## D-047: one placement run is not a timing measurement, 2026-10-01

Symptom: the same synthesized netlist (byte-identical in every run) at a 20 ns clock, timed after global-route repair at ss_100C_1v60, gives worst setup -2.857 / -2.446 / -2.647 ns at placement density 39 / 40 / 41 %, TNS -15.199 / -12.545 / -12.888 ns. Only placement differs. Mean -2.650 ns, range 0.411 ns, standard deviation 0.206 ns; in all three the five worst endpoints are among the conv image-address flops _27194_ to _27199_. Density 40 is the best of the three, so comparing one run of a changed design against -2.446 ns would be biased against the change. Rule from here: an RTL change is timed as the mean over the same three densities against -2.650 ns and counts as a gain only above 0.411 ns, and the image-address flops must leave the five worst endpoints. A tree that removes one unused wire gives an identical netlist and the identical -2.446 ns: for a given netlist the flow is deterministic. Evidence: branch phase2-addr, docs/evidence/phase2_noise_20ns_2026-10-01 (b68db04).

## D-048: the signoff checkers were tested with planted faults, 2026-10-02

Symptom: none; a clean DRC, LVS or STA report proves nothing until the same check is shown to fail on a known fault. Three faults planted in copies of the signoff database, each run through the unchanged signoff check. DRC: a met1 spacing violation at x 9.93 to 11.07 um, y 10.07 to 10.17 um in copies of the GDS and DEF; KLayout reports 1 m1.2 there and 0 elsewhere (816 s), hybrid Magic 2 met1.2 there and 0 elsewhere (678 s). LVS: input A of X_34984_ (and3_1) moved from net3060 to a new net in a copy of the extracted SPICE; Netgen reports "Netlists do not match", 30,805 nets against 30,804, and names both nets (48 s), where the real database matches uniquely. STA: the clock period cut from 30.0 to 27.0 ns in a copy of the SDC; worst setup -1.5535 ns against 1.4465 ns, exactly 3.0 ns lower, on the same path _42633_ to _42816_, with hold and the minimum period (28.55 ns) unchanged. Problem found while building the DRC fault: the prBoundary shape (235/4) covers the whole die and blocked the "planting area is empty" check. Evidence: docs/evidence/drc_canary_2026-10-01 (e57fd62), lvs_canary_2026-10-02 (2547e2a), sta_canary_2026-10-02 (d2a2e97).

## D-049: TNS 0 measured, not assumed, 2026-10-02

Symptom: the standalone timing table showed the flow's TNS and called the standalone TNS 0 by definition, because every worst slack is positive. A column that can only print 0 proves nothing. The committed per-corner scripts, rerun with total and worst negative slack and report_tns, give setup and hold TNS 0.0000 at all 9 corners with worst slacks equal to the committed table to 4 decimals, and setup TNS -4.8226 ns on the 27.0 ns clock fault of D-048. Scope: the same OpenSTA engine, database, SPEF and SDC as the flow through its own script, so this shows the numbers reproduce; it is not a second-tool signoff. Evidence: docs/evidence/sta_tns_2026-10-02 (a4f2f55).

## D-050: the Magic GDS boundary was twice the die because of a unit mismatch, 2026-10-02

Symptom: the Magic stream-out of the signoff run draws its prBoundary box (235/4) at 0 to 4,400 um on a 2,200 um die, while the KLayout stream-out draws it at 2,200 um; the drawn layers of the two files XOR to 0. First explanation (mine), from the stream-out log: reading the SRAM GDS rescales Magic's internal grid, and a FIXED_BBOX set before the rescale keeps the old units. Wrong: a reproduction gives box values 0 0 440000 440000 for the 2,200 um box both before and after the GDS read. Cause: OpenLane 2.3.10's mag_gds.tcl sets property FIXED_BBOX from box values, which Magic 8.3.621 returns in internal units (0.005 um under magscale 1 2), while FIXED_BBOX is taken in lambda (0.01 um) and doubled when set; it reads back as 0 0 880000 880000. The SRAM's FIXED_BBOX in the same run is doubled the same way. A two-cell test written to GDS and measured in KLayout gives a 4,400 um boundary as OpenLane sets it and 2,200 um with the values halved, with the drawn shape identical. No effect on the drawn layout or on LVS; the shipped GDS is the KLayout stream-out. Evidence: docs/evidence/prboundary_rootcause_2026-10-02.

## D-051: detailed routing starts with met1 shorts in the logic core, not at the SRAMs, 2026-10-02

Symptom: none; the signoff run's detailed routing converged (16,259, 7,594, 6,729, 506, 12, 0 violations over iterations 0 to 5), but where the violations start was not known. The routing step was rerun alone from the signoff run's saved input with DRT_OPT_ITERS 0 and 1 and reproduced 16,259 and 7,594 exactly. After iteration 0, met1 holds 12,680 of the markers (78.0 %) and shorts are 62.6 %; 0 shorts lie within 20 um of an SRAM outline, and the densest bins are in x 1,000 to 1,500 um, y 750 to 1,450 um. After iteration 1 the same picture holds (5,913 shorts, 0 near an SRAM). A first attempt to run the routing script by hand failed: OpenLane passes 45 settings through the process environment, not the step's _env.tcl, so the step had to be rerun through OpenLane itself. Evidence: docs/evidence/drt_marker_map_2026-10-02.

## D-052: stopping a guarded run by its process group missed the simulator under timeout, 2026-10-02

Symptom: after kill -- -2500 on the SRAM probe's recorded process group, ngspice kept running. timeout puts the command it starts into its own process group, so the simulator sat in process group 13677 inside session 2500 and the group kill never reached it; the guard reported the group ended while ngspice ran on. power_watch was not affected, because it finds processes by session. Fix: the stop instruction in scripts/run/README.md now also stops every process group in the run's session. Evidence: the probe's process listing (session 2500: timeout 13677 and ngspice 13678 in group 13677), stopped at 12:55.

## D-053: coverage gaps closed with real images; FSM coverage needed a monitor, 2026-10-02

Symptom: the first coverage run (5 images, 7 tests) left 16 line points never hit, and verilator_coverage printed no totals for the type filters because 5.048 prints a "Coverage Summary" block instead of a "Total coverage" line. Counting straight from coverage.dat gave the same numbers as the tool. Each never-hit point was checked against the RTL: the requantization clip, result bit 3 and three AXI decoder paths were real test gaps; the rest cannot be reached. The bit-exact golden model, run over the first 1,000 test images, found real images that pass 127 before the clip in conv1, conv2 and fc1 (236, 60, 54) and the first 8 and 9 (61, 7). A new test with those images and the missing AXI accesses took line coverage of the design RTL from 109 to 113 of 125, with RTL equal to the golden model on all five images; the 15 points still never hit are each unreachable, with the RTL line that proves it. Second problem: --coverage-fsm reported 0 of 0. Three small FSMs built on the same Verilator show that 5.048 only covers an FSM marked with /*verilator fsm_state*/. The RTL was left unedited and a cocotb monitor on the five state registers measured FSM coverage instead: every state entered, and every transition written in the RTL taken (10, 26, 11, 5 and 5). Evidence: docs/evidence/coverage_2026-10-02.

## D-054: the final netlist is equivalent to the synthesis netlist; EQY could not partition it, 2026-10-03

Symptom: none expected, but no check had shown that placement, CTS, routing and the two hand-scripted ECO passes left the logic unchanged. EQY was tried first, with the synthesis netlist as gold and the signed-off final netlist as gate, and failed five times at partitioning on conflicting name matches: names inside the flattened cell models, then nets split by buffers the resizer inserted (fb_wr_addr[0] and net6454, the same signal that stopped the earlier RTL attempt in LIM-05). EQY pairs nets by name, and place and route splits and renames nets. Method changed to combinational equivalence with registers matched by instance name: both netlists keep the same 2,583 flops and 11 SRAMs, so each is cut at those pins into pure logic with identical ports, and ABC proves the Yosys miter. Two bugs in the cutter were found and fixed on the way: generated assigns ended in an escaped name that swallowed the semicolon, and SRAM read ports left open in one netlist and tied to no-connect nets in the other gave different port lists. Result: equivalent (ABC UNSATISFIABLE, 0.01 s, 0 AND nodes after structural hashing), comparing every flop D and clock pin, the SET_B pins, every SRAM input and the block outputs; a canary with one gate changed is found (SATISFIABLE, 0.07 s). Also found: the synthesis netlist of the signed-off run is 027c3a48, not cb9a875a, the netlist the partial RTL-to-netlist EQY of LIM-05 used. Evidence: docs/evidence/netlist_equiv_2026-10-03.

## D-055: the accuracy test can fail, and only on a changed digit, 2026-10-03

Symptom: none; no run had shown that test_real_mnist_images can fail. It passes when the RTL digit equals the Python INT8 golden digit on every image. Method: the RTL reads its weights over AXI from weights/hex/weights_all.hex while the golden model reads the .npy files, so a one-byte change in a copy of the hex file, swapped in by a helper module that sets the test's WEIGHT_HEX before the unchanged test runs, changes only the RTL. The byte was chosen from the golden model's own fc1 outputs as the smallest fc2 weight change that flips exactly one of images 0 to 2: fc2_w[2][28] 75 to -66. Result: the test failed on exactly the predicted image, [(1, 2, 2, 6)], and the other two still agreed. Finding: the test compares only the final digit; the smallest such change was 141 of 255, so faults that move logits without changing the argmax pass. Evidence: docs/evidence/tb_accuracy_canary_2026-10-03.

## D-056: SDF gate-level simulation passes at max_ss and min_ff after four simulator workarounds; zero-delay simulation of the same models gives X, 2026-10-05

Symptom: no gate-level run had ever used real delays (every earlier run compiled the cell models -DFUNCTIONAL with unit delay), and the installed simulators cannot check timing (Icarus ignores $setuphold; Verilator has no SDF). OSS-CVC was built from source. Four problems were found, each reproduced on a toy: CVC ignores the delayed arguments of $setuphold, so the sky130 flops never clock (a patched library copy ties 480 *_delayed nets); its -v reader misreads UDP edge entries (primitives.v compiled as a source); `default_nettype none stays in force across files (netlist compiled first); and its SDF reader rejects escaped instance names with bit-selected ports and then silently drops the rest of the file, with no failing exit code (22 escaped instance names renamed in copies of the netlist and SDF). Without SDF the patched models give digit X (zero-delay race: first spec-only X at 254,986 ns, 72,698 known-to-X events); with the max_ss SDF the same models give the right digit. Result: image 0 matches the golden digit at max_ss and min_ff with 0 X reads and 0 timing violations; a 25 ns canary gives 0 violations because image 0 never exercises STA's four failing endpoints (latest measured D arrival 15.9 ns against 24.7 ns allowed); a 12 ns canary fires setup violations with SDF limits (53,243 in 3 min), on a path the SRAM behavioural model makes 2.576 ns slower than the Liberty arc. Evidence: docs/evidence/sdf_gls_cvc_2026-10-05.

Follow-up (2026-10-05): images 340, 449 and 460, the INT8 golden model's own misses, also give the golden digit (3, 5, 9) at max_ss and min_ff with 0 X reads and 0 timing violations, 929 to 1,401 s each (docs/evidence/sdf_gls_cvc_images_2026-10-05). Four images per corner now pass; this supersedes the "one image per corner" limit above. The testbench and run script changed only to take the image number, expected digit and image file as parameters.

## D-057: RTL equals the synthesis netlist by register cut; seven attempts, 0 synthesis differences, 2026-10-05

Question: is the synthesis netlist (027c3a48, the input to place and route) equivalent to the RTL? A whole-design sequential check did not finish (UNDECIDED after about 1,790 s on both the canary and the real netlist), and the earlier EQY run was partial and on a different netlist (LIM-05).

Method: both designs are cut at every flop and SRAM and compared with one Yosys miter and ABC, one check per netlist flop D and clock pin, SRAM input port and block output (5,736 checks). Flops are matched by name, by the one-hot FSM re-encoding read from the synthesis log, by explicit pairs, or by D-cone. RTL arithmetic goes through the same passes synthesis ran before mapping.

What failed first, and why: in attempt 1, RTL bits with only hidden names were classified dead and left free, so the weight-register checks failed. Attempts 2 to 6 failed on states the design never reaches: synthesis had removed registers whose value equals another register or a constant, and the cut let the two disagree. Each such bit was tied to its partner or constant, and invariants on reachable values were added (filter counter steps of 4; the four filter bases, latched conv bases and bias addresses written together). Every tie and invariant is assumed now and checked one cycle later, and checked again in the first state after reset with nothing assumed. In attempt 6 the last 11 failures read exactly the same register bits on both sides; the counterexamples were unreachable value combinations, not logic differences.

Result (attempt 7): 0 failing checks; the whole miter UNSAT by ABC iprove in 296.70 s; the 32 checks the first pass left undecided also proved one by one; the assumptions are satisfiable; all 437 ties, 18 invariants and 6 FSM rules hold in the reset base case. A port canary is caught at s_rdata only. The first FSM canary cell turned out to be logically invisible at the state flops; a targeted one (nand2 to nor2 on _20785_) fails six one-hot state checks including u_fsm.state[4]. Evidence: docs/evidence/rtl_netlist_equiv_2026-10-05. Limits: illegal FSM codes are outside the claim; memory_map and the arithmetic passes are trusted, not proven.

## D-058: SRAM read arc by SPICE not affordable on this laptop; bounded-scaling fallback taken, 2026-10-05

Three attempts to simulate one read of the 1 kB SRAM macro with ngspice: the full macro ran out of memory or time (2026-10-01, 2026-10-02); a netlist trimmed to the read row and read columns (1,080 of 8,192 bitcells) ran 1,208 s on 6 simulated ns and then hit the 3 GB limit; a final run set the data by initial condition and simulated only one 12 ns read. Result: exit not met: run rc 1, wall 1207 s, peak 2992444 kB, measured bits 0; LIM-01 stays; bounded scaling from the vendor TT library. Evidence: docs/evidence/sram_trim_read_2026-10-05. The data is set by initial condition rather than written, and only the read arc is in scope.

Correction to D-058 (2026-10-05): both SPICE runs of the trimmed netlist ended the same way, at almost the same wall time and peak memory, although their decks differ; memory stayed near 0.69 GB and then rose to the 3 GB limit within minutes. The root cause was not found and was not investigated further (docs/evidence/sram_trim_read_correction_2026-10-05).

Second correction to D-058 (2026-10-06): the trimmed run's memory log also holds samples taken after t50_06 ended, because each deck's sampler outlived its deck (run.flag recreated by the next deck) and kept the t50_06 label. Recomputed using only samples inside each run's own window; the claim that its memory stayed flat until the last half minute is withdrawn (docs/evidence/sram_trim_read_correction2_2026-10-06).

Scope note to the second correction of D-058 (2026-10-06): its list of superseded lines came from a text search that also matched unrelated journal lines; only the trimmed-run onset cells of the first correction are superseded, and the plateau statement was rechecked inside each run window (docs/evidence/sram_trim_read_correction2_scope_2026-10-06).

## D-059: SRAM timing at SS and FF from scaled estimate libraries, 2026-10-06

Symptom: the SRAM ships only a TT Liberty (LIM-01) and the SPICE route did not fit on this laptop (D-058).

What was done: SS and FF copies of the TT file with every delay, transition and constraint table scaled by the largest ss/tt (1.93) and smallest ff/tt (0.62) delay ratio of sky130_fd_sc_hd cells at a common slew and load, then STA at all 9 corners with two vendor-TT controls that reproduce the signoff numbers.

Result: worst over the 9 corners: setup from the SRAM +6.060 ns (max_ss_100C_1v60), setup into the SRAM +16.206 ns (max_ss_100C_1v60), hold from the SRAM +14.870 ns (nom_ff_n40C_1v95), hold into the SRAM +0.165 ns (min_ff_n40C_1v95). Setup from the SRAM fails only at 8.53 x the SS estimate (16.47 x TT). No negative slack; no SRAM hold fix needed. The libraries are labelled estimates in their headers; the signoff database still uses TT.

Evidence: docs/evidence/sram_corner_est_sta_2026-10-06.

## D-060: SRAM address-pin slew target and cause, 2026-10-06

Symptom: 220 max-slew violations at max_ss, all on SRAM addr0/addr1 pins (0.04 ns Liberty limit, the top of the characterized range), waived as LIM-15.

What was measured: loads, drivers and wire share of every address net; the smallest standard-cell transition at those loads at ss_100C_1v60; the driver origin.

Result: max_ss: 216 of 220 above the target; max_ff: 32 of 206 above; wire fraction min 0.25 median 0.34 max 0.85; driver prefix counts above target: {'load_slew': 110, 'wire': 99, 'max_cap': 4, 'max_length': 3}.

Decision: Target 0.077 ns at max_ss = 0.04 ns x 1.93 (the SS/TT delay factor used for the SRAM estimate libraries in docs/evidence/sram_corner_est_sta_2026-10-06). Exit for the final re-signoff: DRV 0 except SRAM addr0/addr1 max_transition rows, each at or below 0.077 ns at max_ss after the floorplan loop, each listed with its slew.

Evidence: docs/evidence/sram_addr_slew_2026-10-06.

## D-061: floorplan trial with flipped SRAMs, 2026-10-06

Question: does moving the 11 SRAMs (6 flipped or rotated) and all IO pins to the west edge cut the feature-buffer write-data wiring by at least 20 % without losing timing at any corner?

Result: din distinct-net length 49569 -> 33093 um (33.2 % reduction; kill threshold 20 %; model prediction 49.2 %); all macro signal nets -26.6 %; IO nets +338 um with all 88 ports on the west edge; worst slack at 9 corners after routing: setup 2.263 ns (max_ss 2.263 ns; signoff 1.446 ns), hold 0.126 ns; no corner negative; signoff checks on the Magic 8.3.489 GDS: XOR count 0, layers none, KLayout DRC klayout DRC 0 (baseline so_ef854d9: klayout__drc_error__count=0), LVS clean (design__lvs_device_difference__count=0 design__lvs_error__co); antenna after routing 33 nets (pre-ECO baseline so_ef854d9 at the same step: 41); SRAM address pins above 0.077 ns at max_ss 219 of 220, worst 0.43 ns (signoff 216 of 220, worst 0.34 ns).

Limits: the macro move and the IO move ran together, so their split is estimated by the placement model only. The model predicted 49.2 % for din; the routed result is 33.2 %. Antenna and SRAM address-slew rows remain for the repair passes.

Evidence: docs/evidence/floorplan_trial_flipped_srams_2026-10-06.

## D-062: Magic version, not OpenLane, doubles macro FIXED_BBOX, 2026-10-06

Symptom: the trial's Magic and KLayout GDS differed by 15,035,709 shapes; all 6 flipped or rotated SRAMs sat one macro height or width off in the Magic GDS only.

Cause: OpenLane 2.3.10 scripts (common/read.tcl line 79, def/mag_gds.tcl lines 47 and 54) set FIXED_BBOX from internal-unit values. They are written for Magic 8.3.489, which OpenLane 2.3.10 is built against. Since Magic 8.3.606, FIXED_BBOX is parsed in lambda, so the same values double. The Magic on PATH here is 8.3.621 (~/.local/bin/magic). D-050 (die boundary at 4,400 um) is the same cause.

Fix: Magic 8.3.489 from rev 0c36365 in its own prefix (~/tools/magic-8.3.489), first on PATH for Magic steps. Proof: die boundary 2,200 um; trial Magic GDS 11 of 11 SRAMs at the configured placement, XOR 0; the signed-off database re-streamed with 8.3.489 matches both signed-off GDS files on every compared layer. Upstream note: OpenLane 2.3.10 scripts are incompatible with Magic 8.3.606 and later.

Evidence: docs/evidence/floorplan_trial_flipped_srams_2026-10-06 (README, chain/, magic_8.3.621/).

## D-063: trial floorplan adopted, 2026-10-06

Decision: config.json takes the MACROS placement and orientations and the west-edge pin file of the trial (D-061). Like for like at the same flow step before ECO: max_ss setup 2.263 ns against 1.671 ns for the previous floorplan; din 33.2 % shorter; antenna 33 nets against 41. Limits: macro and IO moves not separated; carry-over to the next RTL revision unverified; SRAM address slew worse (worst 0.43 ns), repaired next.

Evidence: docs/evidence/floorplan_adopted_2026-10-06.

## D-064: repair-only SRAM Liberty for the address slew rejected, 2026-10-06

Tried: the whole flow on the adopted floorplan (run p4slew_r1) with an SRAM Liberty whose addr0 and addr1 max_transition is 0.077 ns instead of the vendor 0.04 ns, so the resizer aims at the D-060 target. Result: 220 of 220 address pins above 0.077 ns at max_ss (median 0.1547, worst 0.3672) against 219 of 220 (median 0.1362, worst 0.4297) without it; at nom_tt after the first repair 203 pins above 0.077 against 107. The resizer repairs toward the limit it is given, so a looser limit gives less repair. All 9 corners stay positive (max_ss setup 1.986 ns against 2.263). An earlier 1.8x "wiring-estimate gap" compared nom_tt mid-flow numbers with max_ss post-route numbers; at equal corner it is 1.11x. The resizer already repairs at max_ss (RSZ_CORNERS), so why it stops near a 0.136 ns median there is open.

Decision: not adopted; the address-slew fix moves to the full flow on the next RTL revision.

Evidence: docs/evidence/sram_addr_slew_repair_lib_2026-10-06.

## D-065: SRAM half-cycle read needs no deliberate clock skew at 19 ns, 2026-10-06

Measured at 9 corners on the adopted floorplan (p4trial_r2): the SRAM-launched half-cycle read has +6.868 ns at max_ss (floor 16.264 ns) against +6.473 ns (floor 17.055 ns) on the signoff database. At 19 ns it keeps +0.955 ns with the SS SRAM estimate (floor 17.090 ns) and +1.368 ns with the TT SRAM Liberty. The clock tree already gives each SRAM its clock 0.026 to 0.555 ns before the capturing flops.

Decision: close the item as measured; the exit reads "half-cycle read slack before/after the adopted floorplan, at 9 corners; deliberate SRAM clock skew not needed at 19 ns". Revisit if any period target is 17.1 ns or less. The new-RTL measurement belongs to its first full run, not to this item.

Evidence: docs/evidence/sram_halfcycle_read_2026-10-06.

## D-066: synthesis ran Yosys 0.46 through an untracked host wrapper while deps.txt recorded 0.65, 2026-10-14

OpenLane 2.3.10 runs synthesis as `yosys -y <script.py>`. On the signoff laptop `/usr/local/bin/yosys` was a 242-byte wrapper (sha16 a4be6f5448183e0b) that sent `-y` calls to Yosys 0.46 (git sha1 e97731b9) in the openlane2 2.3.10 image, by tag, and every other call to the native Yosys 0.65+57 (9d0cdb855). The wrapper was not in the repo, so a fresh machine could not rebuild the netlist with the same tool. reproduce_19ns.sh recorded `yosys -V`, which takes the native route, so the three committed deps.txt files say 0.65.

Measured: all 24 synthesis logs on disk, including the reproduction runs r19 and repro1, start with Yosys 0.46 (git sha1 e97731b9); a `-y` probe through the wrapper prints the same banner; the image tag resolves to digest sha256:37c3bd4ea0534a276cb2deb88d601044857bad2807b9bc5b36efe9d02c62624e.

Decision: the wrapper is tracked as scripts/tools/yosys_docker_wrapper.sh and pinned by digest (ecf5863). reproduce_19ns.sh stops before the flow unless `yosys -y` reports 0.46, records both routes in deps.txt and fails if the synthesis log does not show 0.46. The committed deps.txt files stay as recorded; docs/REPRODUCE.md says which line is wrong and why.

Evidence: docs/evidence/yosys_route_2026-10-14.

## D-067: the hold-fix cells follow the hold target, not clock skew; the worst hold skew is a half-cycle SRAM path, 2026-10-14

Measured on p63_19ns_eco with the corner setup of docs/evidence/input_hold_cells_19ns_2026-10-14: OpenSTA arrival at every clock pin, report_clock_skew -hold, and report_checks -through every hold cell at min_ff.

Clock latency at min_ff: 2,715 flop CLK pins 0.8798 to 1.1631 ns (median 1.0527), SRAM clk0 0.8805 to 1.1362, clk1 0.9308 to 1.1344. At max_ss the flops span 2.5616 to 3.4455 ns.

The worst hold skew in the metrics (-1.3969 ns at max_ss) is launch u_feat_buf.g_sram[3].u_sram/clk1 on the falling edge at 2.3855 ns to capture _29073_/CLK at 3.4455 ns, with 0.25 ns clock uncertainty and -0.0870 ns CRPR. The launch is the SRAM half-cycle read, so the path has half a period of hold margin; the latency difference is 1.0600 ns. At min_ff the worst hold skew is -0.6202 ns (latency difference 0.2719 ns).

The 3,195 hold cells (2,424 inserted after CTS, 771 after global route) capture at 2,434 distinct sinks: flop 3,159, sram clk0 33, sram clk1 3. 315 of them (9.9 %) capture at a sink in the top latency decile, against the 10 % expected if latency played no part. The target per path is the SDC hold uncertainty of 0.25 ns plus a repair margin of 0.1 ns before routing and 0.2 ns after global route, applied at every STA corner (HOLD_VIOLATION_CORNERS *). At min_ff the worst path through each hold cell has 0.1244 to 1.7218 ns of hold slack (median 0.4283); 3,183 (99.6 %) are above 0.2 ns.

Decision: no change to the frozen design. The README gives the hold-cell count with this cause. Whether the cells exceed the target needs the same trace at max_ff, the worst hold corner of the design; not measured.

Evidence: docs/evidence/clock_latency_hold_19ns_2026-10-14.

## D-068: test_pool failed 3 of 5 because its monitor filed the last writes under the next state, 2026-10-21

tb/test_pool/test_pool.py sorted every feature_buffer write by the FSM state in the same cycle. The requantizer writes land two cycles after the FSM issues them (the three-stage requantizer in fsm_controller.v), so the last conv1 writes, addresses 5406 and 5407, arrive with the FSM already in state 3 (POOL1), and the last conv2 writes, 1934 and 1935, in state 5 (POOL2). The monitor dropped them, and the conv1 and conv2 checks reported mismatches on exactly those addresses.

The RTL was right: the same writes are in the buffer, and test_top matches the golden digit on all 50 images. The fix is in the test. A write is filed under the last conv state if it lands within 16 cycles after that state. test_pool 5/5 after the change (71ba355).

## D-069: the AXI4-Lite slave needed address and data in the same cycle, 2026-10-22

A review of rtl/axi/axi_lite_slave.v against the AXI4-Lite channel rules found three gaps. A write completed only when AWVALID and WVALID were high together; a new write was not held back while BVALID waited for BREADY; and ARREADY could rise while RVALID was still high. The testbenches always drive address and data in the same cycle, so no test had failed.

I wrote the four tests first (AW before W, W before AW, a second write waiting for B, a read held off while R is pending), and all four failed on the old RTL. The fix (d06d506) gives AW and W their own holding registers, commits a write only when B is free, and keeps ARREADY low while RVALID is high. test_axi 8/8, and test_top 50 of 50 before and after. Synthesis goes from 2,715 to 2,753 flip-flops. The signed-off layout still has the old slave (DECISIONS.md DEC-13, WAIVERS.md W-AXI).

## D-070: CI failed at checkout inside the OpenLane image, 2026-10-22

The synthesis workflow ran the whole job inside the openlane2 image. GitHub's runner starts its own Node inside the job container for actions such as checkout, and in this image that failed at once: `exec /__e/node24/bin/node: no such file or directory`. No step after checkout ran.

The workflow now runs on the runner itself. Checkout, cache and artifact upload run there, and volare and OpenLane run in the pinned image through `docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp`, with the PDK in /home/runner/pdk (904d216). A local run of the same commands passed first; GitHub run 39658578253 then passed with 2,753 flip-flops and RESULT PASS.


## D-071: Input hold at the slow corner padded the AXI write decode, 2026-10-23

p82_19ns_iomodel (c5ac69a) moved the AXI input delays onto the clock tree: -min 0.3 + 0.954 = 1.254 ns, -max 6.0 + 3.459 = 9.459 ns, from the insertion measured on p81. It passed DRC, LVS and XOR with setup +0.403 ns at max_ss (p81 +0.617) and 828 hold buffers (p81 767). The worst setup path, s_awaddr[1] to _29537_, still carried 4 dlygate4sd3_1 cells: 4.76 ns of the 11.12 ns after the input delay.

STA on p82's final odb and SPEF shows what each cell was for. Without its delay cells the s_awaddr[1] branch through hold2515 and hold61 has +0.279 ns hold slack at min_ff and -0.802 ns at max_ss. s_wdata[29] to _29537_ through hold146 is -0.815 ns at max_ss without padding, and the worst hold path in the design at max_ss, s_awvalid to _29545_, is +0.354 ns with hold64 and -0.726 ns without it. Only hold147 fixes a fast-corner path, the feedback of _29537_ onto itself (+0.050 ns at min_ff without it). One -min input delay serves every corner, while the capture flops get their clock 2.5 to 3.5 ns late at ss, so short input paths fail hold there and the padding lands on the setup-critical path at the corner where each cell costs about 1 ns.

The slave let s_awaddr, s_wdata and s_bready reach wr_go and the register decode in the cycle the handshake finished. A write now takes effect from aw_addr_q and w_data_q the cycle after both halves are held and B is empty (875d372). The AXI inputs reach only the hold registers, the readies, s_bvalid and the read-channel registers. Each write now ends one clock later; image 0 is done after 69,526 status polls, 68,866 before. test_axi 8/8, test_pool 5/5, test_real_mnist 6 passed and 1 skipped with 50 of 50, test_coverage_gaps 3/3 and test_layer_cycles 1/1 pass on the new slave; the 500-image run gives 497/500 with the same misses on 340, 449 and 460, and 500/500 equal to the INT8 model (docs/evidence/regression_500_2026-10-24.log).

p83_19ns_axireg (875d372, same SDC) passes DRC, LVS and XOR with setup +1.865 ns at max_ss and hold +0.107 ns at max_ff. The worst setup path is now flop to flop, _29106_ to _29184_, and its 3 delay cells are hold fixes: hold3189 and hold130 sit on the feedback of _29106_ and _29184_ onto themselves, which have +0.176 and +0.048 ns at min_ff without them, under the 0.2 ns margin; hold129 is one of 3 cells on s_wdata[30] to _29184_, -0.886 ns at max_ss without them. The worst hold path at max_ss is now s_araddr[0] to _31718_, a pin-to-register path. Hold buffers went from 828 to 896; where the extra ones sit was not counted. The ECO for the 226 max-slew violations and 31 antenna nets has not been run on this layout.

## D-072: Ring floorplan with a 10 um macro halo and a post-route antenna ECO, 2026-10-25

The 2.6 die work started on the 3 x 4 macro grid at x 2060 um with 40 um channels. Every narrower die was worse than the one before. p85b_19ns_die1900 reached signoff with setup +1.1005 ns but hold -0.0276 ns at max_ss on 2 AXI input paths and 40 max-cap pins, all on SRAM dout1 of feature bank 2. p85b_19ns_die1750 had setup +0.294 ns, hold -0.053 ns at max_ss, 39 max-cap pins, 1.600 m of wire against 1.421 m, and one KLayout npc.2 marker on an and3_1 next to a tie cell. p85b_19ns_die1650 did not place: GPL-0302 asked for 41.233 % density against PL_TARGET_DENSITY_PCT 40, with 84.7 % of the core taken by macros and halos. These points also cut the channels from 72-87 um to 40 um, so die width and channel width moved together and the grid result is not a clean width curve.

The ring keeps the 11 SRAMs on the die edges with the logic in the middle and all pins on the north edge. p87_19ns_ring_c40 (40 um channels) passed with setup +0.9236 ns at max_ss and hold +0.1133 ns at min_ff, and p87_19ns_ring_c60 (60 um) with +0.2335 and +0.0851 ns. Both cleared the max_ss input hold that failed on the grid. c40 still had 44 max-cap pins, all feature-bank dout1, worst 0.06374 pF against 0.0276 pF; c60 had none. With FP_MACRO_*_HALO at 20 um on both sides, a 40 um channel has no standard-cell rows, and the first dout1 buffer ended up about 200 um from the pin (net medians 73.8 to 227.2 um on c40 against 27.6 to 78.7 um on c60). c60 paid for its rows with 0.867 ns more data delay on the same or4 cone while the clock latencies moved by less than 0.13 ns.

Both ring runs had PDN-0110: 26 on c40 and 58 on c60. A standard-cell met4 strap stops about 10 um from a macro edge (FP_PDN_*_HALO 10), and where a met5 strap lies partly over that end the via is dropped. I had folded the PDN-only check into the full runs, but PDN-0110 is a warning, so the flow carried on, and a 4 minute check became two full runs. The generator now moves the weight banks and the image buffer off the halo line on the side facing the centre, but the PDN-only run p88_ring_c40_pdn still showed 20 on the weight banks' bottom side, which it does not screen. On p87_19ns_ring_c40 every VDD and VSS shape is connected and static IR at ff 1.95 V is 1.41 mV edge-fed and 0.339 mV with strap sources, against 1.34 and 0.236 mV on p63, with the worst nodes more than 150 um from the dropped vias. The PDN gate is now 0 PDN-0178, 0 PDN-0179, 0 errors and all shapes connected, with PDN-0110 counted.

p89_19ns_ring_c40 and p89_19ns_ring_c40h10 differ only in the macro halo, 20 against 10 um. Halo 10 gave max-cap 0 at all 9 corners (38 at halo 20), dout1 medians of 17.5 to 76.4 um, 6 routing iterations against 11, setup +2.2199 ns at max_ss and hold +0.1402 ns at min_ff. It also gave 52 antenna nets against 45, and 21 violating pins within 30 um of an SRAM against 14, with the worst at 8.08 and 7.77 times the limit (met3, 3232.50 and 3106.12 against 400.00). The extra pins are the buffers that now sit in the channels, the same ones that fixed max-cap. p89_19ns_ring_c40 also came out 1.52 ns better in setup than p87_19ns_ring_c40 after macro moves of 24.48 and 2.72 um, which is more than a move that size explains; the run-to-run spread is not measured yet (2.12).

scripts/eco/antenna_post_route.sh with the TT library and no swaps or inserts took the halo-10 run from 52 antenna violations after its first route to 1, 1 and 0 after three repair loops, with 142 diodes added to 538 and 0 route DRC markers on every pass. Signoff resumed as p90_19ns_ring_c40h10_ant: antenna, KLayout DRC, LVS and XOR 0, max-cap 0 at all corners, setup +2.2569 ns at max_ss and hold +0.1402 ns at min_ff. Hold at max_ss fell from 0.1722 to 0.1278 ns; with the spread unmeasured, I do not read changes that small as signal.

Stage 2 continues on config_ring_c40_h10.json (2084.08 x 2058.56 um, 16.3 % std-cell utilization), with the antenna ECO as a step of its flow that 2.10 runs again on the final layout. Still open: 220 SRAM address and 18 other max-slew pins at max_ss, IR on the chosen layout itself, and the run-to-run spread. Evidence: docs/evidence/ring_floorplan_2026-10-25.

## D-073: Repeat run of the halo-10 ring config, 2026-10-25

D-072 left the run-to-run spread unmeasured, so the 1.52 ns setup gap between p87_19ns_ring_c40 and p89_19ns_ring_c40 could not be split between the macro moves and noise. p91_19ns_ring_c40h10_rep ran config_ring_c40_h10.json (sha16 23fe68498c633aa5) again with nothing changed, on the same laptop and tool install as p89_19ns_ring_c40h10. It finished with rc 0 in 66 min 46 s.

Both runs have synthesis netlist sha16 80da9d7346ff7008, and steps 1 to 57 write byte-identical .v, .def, .odb, .sdc and .spef files. 288 of the 289 final metrics match, including every timing, DRC, antenna and XOR value. The one that moves is the VSS average IR drop at nom_tt, 1.98258 against 1.96638 uV, from 57-openroad-irdropreport reading the same ODB in both runs.

The first raw file difference is at 58-magic-streamout. With the BGNLIB and BGNSTR dates zeroed the KLayout GDS matches, and the .mag matches without its timestamp line, but the Magic GDS still differed. 156 library cells inside the SRAM macro carry a two-character prefix, N0_ in p89 and E3_ in p91, and the macro's 5847 SREFs to them change with it. With the prefix stripped from structure names and SREF names all 399 structures match. A raw sha of the Magic GDS therefore cannot show that two runs are the same; 2.10 and the release check have to compare the KLayout GDS with dates zeroed, or strip the prefix first.

From one repeat on one machine, the run-to-run spread of this flow is 0 for netlist, layout and timing, and 0.016 uV for that one IR average. The 1.52 ns between p87_19ns_ring_c40 and p89_19ns_ring_c40 therefore comes from what changed between their inputs, not from run noise. This does not cover another machine, another tool build or a different thread count.

## D-074: Clock pin moved above the CTS root, a negative result, 2026-10-26

The clk pin sat at x 21.39 on the north edge only because the pin order was `.*` and clk sorts first. The CTS root clkbuf_0_clk sits at (1041.90, 1066.24), so on p90 the root net clk was 2010.0 um routed. config_ring_c40_h10_clk43.json differs from config_ring_c40_h10.json only in FP_PIN_ORDER_CFG: clk moves to slot 43 at x 1030.17, directly above the root buffer, and the 43 pins in slots 1 to 43 (rst to s_rdata[25]) each move one 23.46 um slot west, so the run changed clk and those 43 pins together. The PDN-only run p94_ring_c40h10clk43_pdn gave the same 59 PDN-0110, 0 PDN-0178, 0 PDN-0179 and 0 errors as p88_ring_c40h10_pdn with both nets connected, and p97_ring_c40h10clk43_io put all 88 pins on their expected slots.

p98_19ns_ring_c40h10_clk43 kept the root buffer at (1041.90, 1066.24) and routed the root net in 1001.2 um against 2010.0 on p89_19ns_ring_c40h10, with 1003.05 um predicted from the pin and buffer positions. Standalone STA reproduced the flow's worst slack at all 9 corners of both runs. At max_ss the arrival at the root buffer input fell from 0.0498 to 0.0188 ns and at the level-1 inputs from 0.5163 to 0.4638 ns, but by level 3 it was 1.4186 against 1.4240 ns and at the leaf buffers 2.6784 against 2.6812 ns. The mean flop clock arrival moved by -0.0106 to +0.0079 ns across the 9 corners (3.0488 to 3.0567 ns at max_ss), setup skew at max_ss went from 1.3825 to 1.4197 ns and hold skew from -1.3788 to -1.3773 ns. Clock wire went from 58,958.2 to 59,783.1 um in total.

p98 also brought one max-cap violation that p89 h10 did not have, u_feat_buf.g_sram[5].u_sram/dout1[6] at 0.027988 pF against 0.027560 at max_ss, and only at the three max-RC corners. The worst input-port hold at max_ss went from 0.1722 ns on s_bready to 0.2281 ns on s_wvalid, a different path. Setup at max_ss fell from +2.2199 to +1.8060 ns and max-slew rose from 238 to 256; those come from placement moving with the pins and were not used to decide.

The root wire was about 1.6 % of the 3.05 ns mean insertion delay at max_ss; the rest is in the six buffer levels and the leaf nets of the tree. I did not run the antenna ECO on p98, because the ECO does not rebuild the tree: p89 h10 to p90 moved flop clock arrivals by at most 0.0431 ns. Stage 2 stays on config_ring_c40_h10.json with p90; the clk43 files stay committed and unused, and p98 stays in the ledger as a failed experiment. The arrival read also showed that get_property arrival_max_rise on a clock buffer pin crashes this OpenROAD build unless timing has been updated first.

## D-075: The ledger's hold buffer column counted one repair step, 2026-10-26

forensics/ledger.csv fills hold_buf_count from design__instance__count__hold_buffer, and that metric holds only the cells the last resizer timing step inserted. On p89_19ns_ring_c40h10 the post-CTS step (36) logged `RSZ-0032 Inserted 2396 hold buffers` and the post-GRT step (43) `Inserted 872 hold buffers`. The STA step after each one reported 2396 and then 872, and the ledger kept 872. The final netlist has 3268 instances named hold<N>, which is 2396 + 872 exactly, and 3208 of them are dlygate4sd3_1. Neither log removes a buffer.

forensics/hold_buf_recount.csv counts the final netlist of the 52 ledger runs that still have one on disk. In 31 of them the two RSZ-0032 counts add up to the netlist count. The other 21 are resumed or ECO runs with no repair step of their own and are counted from the netlist only. No run disagrees. The 79 runs without a netlist on disk are not counted, p63_19ns_eco among them. Its 3,195 in the README comes from D-067 (2,424 after CTS, 771 after global route), which counted the netlist, so that number was right.

The README, D-037, PROBLEMS_SOLVED and WAIVERS all quote netlist totals. Only the ledger column and my own notes used the last step. p83_19ns_axireg had 3267 hold cells, not 896, and p90_19ns_ring_c40h10_ant has 3268, not 872, so moving from the grid to the ring changed the count by one cell. At 10.0096 um2 (tt library) the 3208 dlygate4sd3_1 cells take 32,110.8 um2, 10.97 % of p90's 292,735 um2 of standard-cell area, and the 3268 hold cells are 6.83 % of its 47,871 standard cells. 2396 of them come from the post-CTS step at PL_RESIZER_HOLD_SLACK_MARGIN 0.1, so that step is where a hold sweep has to look first.

The ledger rows stay as written and hold_buf_count keeps its meaning, the last step's insertions. The recount file has the netlist number, and forensics/hold_recount.py rebuilds it.

## D-076: SRAM clock leaves, two CTS settings measured, both rejected, 2026-10-27

The plan asked for SRAM clock slew under 0.35 ns, no clock net over about 600 um and insertion under 1.5 ns at SS. I ran two single-key changes of config_ring_c40_h10.json: ctsss sets CTS_CORNERS to max_ss_100C_1v60 (unset, CTS used the STA corners and loaded the nom tt, ff and ss libraries), and cd50 sets CTS_SINK_CLUSTERING_MAX_DIAMETER from 100 back to the OpenLane default of 50. Both passed the PDN gate with the same 59 PDN-0110 and both nets connected. The clock numbers come from the D-067 sink script at max_ss and min_ff on each final database.

ctsss built the same 297 clock buffers as p89_19ns_ring_c40h10. At max_ss the whole tree came out 0.05 to 0.09 ns later (flop clock 2.7446 to 3.3749 ns against 2.6758 to 3.2996), the spread over the 22 SRAM clock pins went from 0.7618 to 0.7340 ns, setup skew from 1.3702 to 1.3835 ns, hold at max_ss from +0.1722 to +0.0423 ns, and the netlist kept 3275 hold cells against 3268. I stopped the queue after its full run and did not run the antenna ECO on it; that folder is kept as eco_ant_ctsss_2026-10-26_stopped and is not used.

cd50 built 423 clock buffers. After the ECO the SRAM pin spread at max_ss fell from 0.7618 to 0.5227 ns and setup skew from 1.3702 to 1.2940 ns, and hold at max_ss rose from +0.1278 to +0.3774 ns, but min_ff stayed at +0.1396 against +0.1402, so the worst hold did not move. It also brought six max-fanout violations, all on level-5 clock buffers (clkbuf_5_*__f_clk) driving 18 to 21 loads against 16, a worst SRAM clock pin slew of 0.7773 ns, over the 0.75 ns signoff limit, and 1.5 % more standard-cell area (297,190 against 292,735 um2).

Neither run meets the plan's exits, and Stage 2 keeps the p90 CTS settings. The worst SRAM clock pin on p90 is feature 4 clk0 at 0.6697 ns; clknet_5_21 drives feature 4 and 5 clk0 directly and clknet_5_0 feature 0 and 1. The vendor Liberty characterises SRAM inputs only up to 0.04 ns, and all 56 of its tables are flat along that axis (dout1 from clk1 is 0.363, 0.392 and 0.508 ns by load only; din0 setup is 0.103 and hold -0.056 ns everywhere), so clock slew at these pins changes no SRAM timing in STA. The real limit is that the model has no slew sensitivity at all, which LIM-15 already states for the address pins.

## D-077: Hold repair margins on the p90 tree, GRT hold margin set to 0.15, 2026-10-27

Three runs changed only the resizer hold margins of p90_19ns_ring_c40h10_ant and kept its clock tree. Clock arrivals and netlist hold-cell counts are in docs/evidence/cts_sram_leaves_2026-10-27/clkcmp_2026-10-27/summary.tsv; worst hold and setup are from each run's final/metrics.json.

| Run | PL hold margin | GRT hold margin | Hold cells in netlist | Worst hold (ns) | Worst setup (ns) |
|---|---|---|---|---|---|
| p90_19ns_ring_c40h10_ant | 0.1 | 0.2 | 3268 | 0.1278 | 2.2569 |
| p112_19ns_ring_c40h10_pl000_ant | 0 | 0.2 | 3272 | 0.0112 | 2.3316 |
| p112_19ns_ring_c40h10_pl005_ant | 0.05 | 0.2 | 3199 | 0.1443 | 2.3051 |
| p113_19ns_ring_c40h10_grt010_ant | 0.1 | 0.1 | 2397 | 0.0544 | 2.2995 |

The PL margin moved the hold-cell count by at most 73. The GRT margin is the lever: at 0.1 the netlist had 871 fewer hold cells than p90. At 0.1, p114_19ns_ring_c40h10_grt010_ant then failed hold at the ff corners after the antenna ECO (nom_ff -0.0087, min_ff -0.0083, max_ff -0.0062 ns), while p90 at 0.2 kept +0.1402 at min_ff. config_final_t1550.json uses 0.15, between the two, and its comment on that key records the same numbers.
