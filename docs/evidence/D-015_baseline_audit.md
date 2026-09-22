# D-015 — 2026-08-14 — baseline audit: the roadmap baseline is a composite of two runs, and the +23 is unattributable

Read-only audit. No run was executed and no RTL, config, or SDC was modified. Every figure below
was read out of `pnr/openlane/runs/`, `docs/`, or `git log` during the session of 2026-08-14.

---

## 1. Every run with a `stapostpnr` step

14 run directories exist under `pnr/openlane/runs/`; 7 have a `stapostpnr` step.

| Run | Step | Setup worst slack @ `max_ss_100C_1v60` | Max fanout violations |
|---|---|---|---|
| `baseline_v3b` | 54 | **−0.534630 (VIOLATED)** | 877 |
| `canonical_v3_postfix` | 54 | 1.757169 | 883 |
| `canonical_v3_zerofix` | 54 | 1.757169 | 883 |
| `canonical_v2` | 55 | 4.908737 | 1182 |
| `canonical_v4_restore` | 55 | 4.724456 | 1205 |
| `canonical_v5_iodelay` | 55 | 4.271946 | 1212 |
| `canonical_v6_rszcorners` | 55 | 4.271946 | 1212 |

No `stapostpnr` step, nothing to report: `baseline_v3`, `golden_v1`, `RUN_2026-08-05_13-56-14`,
`RUN_2026-08-05_18-36-31`, `RUN_2026-08-06_08-16-11`, `RUN_2026-08-06_13-49-45`, `sweep_32ns`.

### Method

**Slack.** The first `slack (MET|VIOLATED)` line in `max_ss_100C_1v60/max.rpt`. The file is sorted
worst-first — verified on `canonical_v2`, where the first slack is 4.908737 and the last is
21.878048 — and `Startpoint:` / `Endpoint:` / `slack` lines count 1000 / 1000 / 1000, so the blocks
are aligned and the first block is the worst path.

These are **worst slack (WS)**, not OpenLane's `__wns` metric. As `docs/SIGNOFF_MANIFEST.md` records,
`__wns` is worst *negative* slack and is clamped to `0.0` when nothing is negative. A run at
WS +4.72 ns reports `__wns` 0.0, which means "no violations", not "zero margin". Quote WS for
headroom.

**Fanout count.** Counted `VIOLATED` lines between the `max fanout` section header and the next
section header, then cross-checked against the report's own `max fanout violation count` line. All
7 agree exactly. The count is uniform across all 9 corners within a run (verified on `canonical_v2`,
`canonical_v4_restore`, `canonical_v5_iodelay`, `canonical_v6_rszcorners` — 9 of 9 identical each).

### Trap: section order in `checks.rpt` varies by corner

An unbounded "count `VIOLATED` after the `max fanout` header" gives **1184** for `canonical_v2`,
not 1182.

Section order is not stable across corners of the same run:

- `nom_tt_025C_1v80` — max slew → max capacitance → **max fanout** (fanout last)
- `max_ss_100C_1v60` — max slew (line 235) → **max fanout** (line 1428) → max capacitance (line 2615)

In `max_ss`, an unbounded scan runs past the fanout table into the max-capacitance section and
absorbs its 2 violations: 1182 + 2 = 1184. **Any fanout count taken from these files must terminate
at the next section header.**

### Footnote on the step-number column

`baseline_v3b` and the two `canonical_v3_*` runs carry `stapostpnr` at step 54; the `canonical_v2`
and later runs carry it at 55. This is not evidence of an abort. `RUN_POST_GRT_RESIZER_TIMING`
is `false` in the step-54 runs, which removes `42-openroad-resizertimingpostgrt` and shifts every
subsequent step down by one. `baseline_v3b` ran to completion: `flow.log` ends `Flow complete.`,
`error.log` is 0 bytes, and steps through `74-misc-reportmanufacturability` plus a populated
`final/` are present.

---

## 2. The roadmap baseline is a composite of two different runs

**The pairing "WS 4.2719 with 1205 fanout violations" does not exist in this repo.** The two figures
come from different runs and cannot be reconciled:

- **4.271946** → `canonical_v5_iodelay` and `canonical_v6_rszcorners`, both at **1212** fanout.
- **1205** → `canonical_v4_restore` only, at WS **4.724456**.

All 9 corners of each run were checked. Because the fanout count is uniform across corners within a
run, there is no corner of `v5`/`v6` reporting 1205 and no corner of `v4_restore` reporting 4.2719.

`canonical_v5_iodelay` and `canonical_v6_rszcorners` are identical on both metrics in all 9 corners —
consistent with D-013-D's finding that `RSZ_CORNERS` changed nothing.

Any roadmap figure quoting both numbers together is describing a run that was never executed.

---

## 3. `u_fsm.state[3] → act_wr_data_w[*]` is the dominant setup path

The same startpoint→endpoint pair dominates setup in all three runs examined:

| Run | Rank of `state[3] → act_wr_data_w` | Slack | Path #1 |
|---|---|---|---|
| `canonical_v2` | **#2** | 5.050017 (→ `act_wr_data_w[4]`) | `u_conv.chan_cnt[2]` → `conv_img_rd_addr_w[11]`, 4.908737 |
| `canonical_v4_restore` | **#1** | 4.724456 (→ `act_wr_data_w[6]`) | same path |
| `baseline_v3b` | **#1** | −0.534630 (→ `act_wr_data_w[6]`) | same path |

In `baseline_v3b` it is also the *only* violating startpoint — all three setup violations are
`u_fsm.state[3] → act_wr_data_w[6] / [4] / [5]` at −0.534630, −0.406839, −0.267953.

The companion startpoint is `u_conv.chan_cnt[2]` in `canonical_v2` and `baseline_v3b`, but
`u_conv.chan_cnt[3]` in `canonical_v4_restore`.

Startpoint instance names differ per run — `_40463_` (v2), `_41292_` (v4_restore), `_38553_` (v3b) —
so the path must be identified by decoding instances against that run's own netlist, not by name
matching across runs.

### Naming trap in the fanout reports

`SYNTH_HIERARCHY_MODE: flatten` produces net names joined with `.`, not `/` — `u_fsm.state[3]`, not
`u_fsm/state[3]`. A text search for `u_fsm/state*` matches nothing in any report.

Worse, the `max fanout` table lists **driver pins under synth-mangled instance names**
(`_40465_/Q`, `fanout1003/X`), never net names. Grepping the table for the string `state` returns
zero hits even when a state net is violating. In `canonical_v2`'s post-PnR report exactly one
`u_fsm.state*` net violates:

```
u_fsm.state[5]   limit 16   fanout 19   slack -3 (VIOLATED)
driver _40465_/Q (sky130_fd_sc_hd__dfxtp_2)
```

Finding it requires resolving every violating pin back to its net through the run's netlist.

---

## 4. The +23 (1182 → 1205) is **unattributed**

`canonical_v2` → `canonical_v4_restore` differ in these substantive `resolved.json` keys:

| Key | `canonical_v2` | `canonical_v4_restore` |
|---|---|---|
| `EXTRA_LEFS` | top-level `*.lef` | `macro_views_v2/*.lef` |
| `EXTRA_GDS_FILES` | `macro_gds/` | `macro_gds_v2/` |
| `MACRO_PLACEMENT_CFG` | `macro_placement.cfg` | `macro_placement_v2.cfg` |
| `DESIGN_REPAIR_REMOVE_BUFFERS` | true | **false** |
| `MAGIC_ZEROIZE_ORIGIN` | true | false |
| `VERILOG_DEFINES` | null | `WEIGHT_HEX_PATH=…` |

`CLOCK_PERIOD` is 30 in both. The ten keys restored by `727d9f9` are **not** in this diff — that
commit restored them *to `canonical_v2`'s values*, so they are equal across this pair by
construction.

**Eliminated by bisection:**

- `MAGIC_ZEROIZE_ORIGIN` contributes **exactly 0**. `canonical_v3_postfix` and `canonical_v3_zerofix`
  differ in that key *alone* — the `resolved.json` diff is a single line — and both report 883 fanout
  violations and identical 1.757169 slack.
- `EXTRA_GDS_FILES` feeds streamout only and cannot move a pre-streamout STA metric.

**Remaining candidates:** `DESIGN_REPAIR_REMOVE_BUFFERS`, `EXTRA_LEFS`, `MACRO_PLACEMENT_CFG`.
`DESIGN_REPAIR_REMOVE_BUFFERS` is the most mechanistically plausible — it governs whether design
repair strips and re-inserts buffers, and 957 of `canonical_v2`'s 1182 violators are resizer-inserted
`fanout*` cells — but that is a hypothesis, not a measurement.

### Why no config-based attribution can be sound here

**`baseline_v3b` and `canonical_v3_postfix` have byte-identical `resolved.json` — the diff is
empty — yet report different results:**

| Run | Date | Worst slack | Fanout |
|---|---|---|---|
| `baseline_v3b` | 2026-08-10 23:11 | −0.534630 | 877 |
| `canonical_v3_postfix` | 2026-08-12 17:00 | +1.757169 | 883 |

`bc8e8b9` ("0E: one canonical SDC at 30 ns; remove three exceptions that never applied") landed
2026-08-12 13:16, between the two runs.

**Config is not a complete description of a run in this repo.** The SDC and RTL move independently of
`resolved.json`. A manifest hashing only the config would have certified those two runs as identical.
`canonical_v2` (2026-08-02 19:38) additionally predates the current git history for these files, so
it can never be retro-certified.

Supporting figures: instance counts are 78,585 (`canonical_v2`), 82,636 (`baseline_v3b`), 105,440
(`canonical_v4_restore`) — the v4 jump tracks `SYNTH_STRATEGY: DELAY 3`.

### What would attribute it

**One run.** Re-run `canonical_v4_restore`'s exact config with `DESIGN_REPAIR_REMOVE_BUFFERS` flipped
back to `true` — one key changed, everything else held. Its fanout count minus 1205 is that key's
contribution; the residual against 1182 belongs to the macro-views/placement pair, but only if the
SDC and RTL are separately confirmed to match what `canonical_v2` actually consumed.

Until that run exists, **the +23 must be recorded as unattributed** and must not be described as
caused by any single key.

---

## 5. `docs/PROVENANCE.md` defects

`docs/PROVENANCE.md` is stale and currently unciteable. Four defects were identified; **three are
confirmed and the fourth is withdrawn** on further evidence (see item 4).

1. **It names a canonical run that does not exist.** Line 5 declares
   `Canonical run: RUN_2026-07-28_16-58-26`, and cites LVS, DRC, and 9-corner timing paths beneath
   it. `ls` on that directory returns *No such file or directory*. Every figure sourced to it is
   therefore unverifiable.

2. **It cites a utilization setting matching no surviving run.** Line 10 states
   `PL_TARGET_DENSITY_PCT 55`. `canonical_v2` is 62 and `baseline_v3b` is 45; no run on disk uses 55.

3. **Its die area conflicts with the generated manifest.** `PROVENANCE.md` line 39 gives
   1,754,360 µm² attributed to `canonical_v2`; `docs/SIGNOFF_MANIFEST.md` line 17 gives
   3.02804E+6 µm² from `canonical_v4_restore` — 1.7× larger. The two figures are attributed to
   different runs, so this is not a strict arithmetic contradiction, but `PROVENANCE.md` presents its
   number as *the* project die area with no reconciliation against the generated manifest, and the
   two documents cannot both be quoted as current.

4. **~~The provenance commit anchors disagree.~~ WITHDRAWN 2026-08-14.** An earlier draft of this
   entry claimed `submission/PROVENANCE.txt` (`git_commit: 764eb899…`) and `docs/CANONICAL_COMMIT`
   (`9d6e994e…`) were competing provenance anchors. **That claim is wrong.** Both SHAs resolve to
   real commits and each correctly records a *different* event:

   - `9d6e994e` — 2026-08-02 23:42:52, *"First valid canonical PnR run (canonical_v2)… setup WNS
     +4.909ns"*. This is the commit at which `check_sources.sh` last passed the signoff gate, which
     is exactly what `docs/CANONICAL_COMMIT` is defined to hold. Its quoted +4.909 ns matches
     `canonical_v2`'s measured 4.908737.
   - `764eb899` — 2026-08-03 00:05:02, the DRV analysis commit. This was `HEAD` when
     `promote_to_submission.sh` ran, which is what that script records by design.
     `submission/PROVENANCE.txt` gives `promoted_at: 2026-08-04T20:22:59+05:30`, and commit
     `86d1a4b` *"submission: promote from canonical_v2"* is timestamped 2026-08-04 20:22:59 — the
     same second. The promotion output was therefore committed one commit *after* the SHA it
     records, which is the correct and expected ordering.

   Neither file can be shown incorrect, so **neither was changed**. Both are generated artifacts
   (`check_sources.sh` and `promote_to_submission.sh` respectively) and must be regenerated rather
   than hand-edited in any case. The only real gap is documentary: nothing states that the two files
   answer different questions. That is a labelling improvement, not a defect in either value.

`PROVENANCE.md` needs correction or retraction. It is the document repo-notes.md points to for deciding
which numbers are citable, and it currently fails that role.

---

## 6. Proposed run manifest

### What exists today

| Artifact | Pins | Verdict |
|---|---|---|
| `docs/PROVENANCE.md` | narrative only | Stale — see §5 |
| `scripts/check_sources.sh` | repo HEAD SHA → `docs/CANONICAL_COMMIT`; gates clean tree + inputs-inside-repo | Right idea, not bound to a run |
| `docs/CANONICAL_COMMIT` | one bare SHA | No run association, no date |
| `submission/PROVENANCE.txt` | GDS sha256 + git commit + timestamp + source run | Closest existing manifest; GDS-only, stale |
| `docs/SIGNOFF_MANIFEST.md` / `gen_signoff.py` | metrics only | Captures none of the four required items |
| `docs/runs/baseline_v3b/` | copies of `config.json`, `constraints_v1.sdc`, `metrics.json` | Right instinct; one run only, copies not hashes |

All four target items are missing: resolved-config hash, SDC hash, `rtl/` git SHA at run time, and
collected tool versions.

### Proposed fields

Every value below was confirmed retrievable from `canonical_v4_restore`.

| Field | Source | Verified value |
|---|---|---|
| `run_tag`, `run_dir` | directory name | `canonical_v4_restore` |
| `run_completed_at` | `final/metrics.csv` mtime | `2026-08-13 10:21:52` |
| `flow_status` | `flow.log` last line + `error.log` size | `Flow complete.` / 0 bytes |
| `git_head` | `git rev-parse HEAD` | — |
| `git_tree_rtl` | `git rev-parse HEAD:rtl` | `77ddbf9c0cfa69c79fef1ed4cabd5b1096c5a553` |
| `git_blob_sdc` | `git rev-parse HEAD:syn/constraints.sdc` | `db3a327c76bf4d9c64a2235542386271fa1567e7` |
| `git_blob_config` | `git rev-parse HEAD:pnr/openlane/config.json` | `a0e8922831057c5d5d6acede5730f7765aa63189` |
| `tree_dirty` | `git status --porcelain` non-empty | — |
| `sha256_resolved_config` | `sha256sum <run>/resolved.json` | — |
| `sha256_sdc_effective` | `sha256sum <run>/*/mnist_cnn_top.sdc` | — |
| `openlane_version` | `resolved.json` → `meta.openlane_version` | `2.3.10` |
| `yosys_version` | `06-yosys-synthesis/yosys-synthesis.log:7` | `Yosys 0.46 (git sha1 e97731b9dda91fa5…)` |
| `magic_version` | `57-magic-streamout/magic-streamout.log` | `Magic 8.3 revision 621` |
| `netgen_version` | `69-netgen-lvs/netgen-lvs.log` | `Netgen 1.5.322` |
| `pdk_version` | volare path in any openroad log | `0fe599b2afb6708d281543108caf8310912f54af` |
| `clock_period` | `resolved.json` → `CLOCK_PERIOD` | `30` |

`git rev-parse HEAD:rtl` is the correct primitive for the RTL item: it is the tree object for `rtl/`,
so it changes if and only if a file under `rtl/` changes, and is stable against unrelated commits.
That is strictly better than the whole-repo HEAD `check_sources.sh` records today.

### Known gaps in the proposal

- **OpenROAD / OpenSTA version has no banner** in the logs checked
  (`13-openroad-floorplan/openroad-floorplan.log`, `55-openroad-stapostpnr/*/sta.log`,
  `44-openroad-detailedrouting/`). Since OpenROAD produces most of the timing numbers, this is the
  one tool version not currently pinnable from run artifacts. It likely needs `openroad -version`
  captured by the run wrapper rather than scraped afterward — confirm before relying on it.
- **A manifest can only certify runs made after it exists.** Runs already on disk, `canonical_v2`
  included, cannot be retro-certified.

### Placement

This belongs as an extension to `scripts/gen_signoff.py` — which already reads the run directory and
already carries the do-not-hand-edit discipline — not as a new hand-maintained document.
`docs/PROVENANCE.md` going stale (§5) is the exact failure mode being addressed. It must also run
*at* run time rather than at signoff time, since `git_tree_rtl` has to reflect the tree as it was
when OpenLane consumed it.

---

## Status

**OPEN.** Nothing in this entry has been fixed. Three follow-ups, in priority order:

1. Correct or retract `docs/PROVENANCE.md` (§5).
2. Run the single `DESIGN_REPAIR_REMOVE_BUFFERS` experiment to attribute the +23 (§4).
3. Implement the manifest in `gen_signoff.py` (§6).

Until (1) and (2) land, the roadmap baseline should be quoted as `canonical_v4_restore`:
**WS 4.724456 ns @ `max_ss_100C_1v60`, 1205 max-fanout violations** — one run, both numbers.
