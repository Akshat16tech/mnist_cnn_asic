# Congestion: the sram line's blocking failure

## Symptom, three independent observations

| Run | Step | Evidence |
|---|---|---|
| sram_v11_grtadj | 01 global routing | `[GRT-0118] Routing congestion too high` |
| sram_v11_grt03_nodiode | 01 global routing | same |
| sram_v10_nodiode | 04 detailed routing | 203,057 violations at the 3rd optimization iteration |
| grt_probe_03 | 01 global routing | 1753 antenna-violating nets, 3942 pins; estimated wirelength 3,373,200 um |

## Not a memory failure

sram_v10_nodiode's DRT log reports memory at 2697.42, 2697.42, 2697.34, 2702.52,
2752.09 MB across 1h40m of iteration 3. Flat, against a 5.79 GiB WSL cap. The
design was not approaching an OOM; it was failing to route. sram_v8's
disappearance at step 44 (no state_out.json, no error.log, log ends mid-iteration
at 23:24:52) remains unexplained but is not this mechanism.

## Mechanism

The macro pitch in macro_placement_v2.cfg was 485.30 um in X and 476.46 um in Y.
The SRAM is 455.3 x 446.46. Channels were therefore **exactly 30.0 um on both
axes** -- the pitch was constructed as macro + 30.

FP_MACRO_HORIZONTAL_HALO and FP_MACRO_VERTICAL_HALO are both 20. Two adjacent
macros project 40 um of placement blockage into a 30 um channel: fully blocked,
with 10 um of overlap. Every standard cell was pushed outside a 1951 x 963 um
region, and every net reaching a macro pin had to cross into a 30 um slot.

Compounding it, from the SRAM LEF:
- OBS blocks met1 and met2 as full-area rectangles (0.62 0.62 454.68 445.84) and
  met3 as a dense partial set. **met4 and met5 are clear** -- over-macro routing
  exists, but only on two layers.
- Pins are on met3 (left edge) and met4 (top and bottom edges). met4 is also
  FP_PDN_VERTICAL_LAYER at 40 um pitch, 3 um width. Bottom-edge pins sit at
  x = 64.6 to 128.9 with 5.44-6.8 um spacing, so PDN straps land across pin rows.

The DRT guide query confirms the squeeze: li1 142,733 / met1 125,771 / met2
77,251 against met3 14,136 / met4 4,567 / met5 653.

GRT_MACRO_EXTENSION was 0.

## Fix applied 2026-08-26

3x3 arrangement, 700 um pitch, die unchanged at 2200 x 2200:

| | Value |
|---|---|
| X origins | 149.96, 850.12, 1550.28 (rightmost extent 2005.58 < 2170 core) |
| Y origins | 149.60, 848.64, 1547.68 (top extent 1994.14 < 2170) |
| X channel | 850.12 - (149.96 + 455.3) = **244.86 um** |
| Y channel | 848.64 - (149.60 + 446.46) = **252.58 um** |

Rows 0-1 hold feature_buffer bank 0 (instances 0-5); row 2 holds bank 1 (6-7)
plus image_buffer. The bank grouping is deliberate -- feature_buffer.v's decode
never activates both banks on one instance.

An earlier proposal to convert image_buffer to a flop array was **reversed**:
784 x 8 = 6,272 flops against a current 2,511 sequential cells is a 3.5x
clock-tree sink increase, and macro count was never the variable. Spacing was.

## Open

Whether 245 um channels clear GRT-0118 is unverified pending the probe.

## Previously attempted, from D-021 (commit 38e2113, 2026-08-21)

`GRT_MACRO_EXTENSION` was raised 0 -> 2 and reverted; the current config carries
0. The two config snapshots committed with that work
(`config.json.pregrt`, `config.json.pregrt2`) differ in that key alone --
`GRT_ADJUSTMENT` is 0.05 in both and in the current config, so despite the
commit subject it was never swept there.

`macro_placement_v2.cfg.grid30`, also committed with D-021, is byte-identical to
the failing pitch (485.30 X / 476.46 Y, 30 um channels). It is a snapshot of the
arrangement under test, not an alternative to it.

The 700 um pitch / 245 um channel arrangement applied 2026-08-26 is therefore
untested, and `GRT_MACRO_EXTENSION` stays at 0 for the probe so channel width is
the only variable.

## Previously attempted, from D-021 (commit 38e2113, 2026-08-21)

`GRT_MACRO_EXTENSION` was raised 0 -> 2 and reverted; the current config carries
0. The two config snapshots committed with that work
(`config.json.pregrt`, `config.json.pregrt2`) differ in that key alone --
`GRT_ADJUSTMENT` is 0.05 in both and in the current config, so despite the
commit subject it was never swept there.

`macro_placement_v2.cfg.grid30`, also committed with D-021, is byte-identical to
the failing pitch (485.30 X / 476.46 Y, 30 um channels). It is a snapshot of the
arrangement under test, not an alternative to it.

The 700 um pitch / 245 um channel arrangement applied 2026-08-26 is therefore
untested, and `GRT_MACRO_EXTENSION` stays at 0 for the probe so channel width is
the only variable.

## Measured, 2026-08-27 — the congestion is on met1/met2, not the macro layers

`RUN_2026-08-27_13-18-13`, 3x3 floorplan at 245 um channels, completed GRT under
`-allow_congestion` (a measurement, not a signoff — the route has 301,158 units
of overflow and hundreds of `GRT-0026 Missing route to pin`):

| layer | resource | demand | usage | overflow |
|---|---|---|---|---|
| li1 | 0 | 72,398 | — | 72,398 |
| **met1** | 663,815 | 533,313 | **80.34%** | **101,478** |
| **met2** | 619,399 | 438,437 | **70.78%** | **69,758** |
| met3 | 428,999 | 199,797 | 46.57% | 35,078 |
| met4 | 196,588 | 81,674 | 41.55% | 16,768 |
| met5 | 55,433 | 21,816 | 39.36% | 5,678 |
| total | 1,964,234 | 1,347,435 | 68.60% | 301,158 |

met1 and met2 carry 57% of all overflow. met3/met4/met5 — the layers macro
geometry most affects — are the least loaded. **The 245 um channel change
addressed the wrong layers.** Channel width is refuted as the binding variable.

Total wirelength 12,234,824 um across 34,789 routed nets.

Cell census, from the same run: 9 macros (1,829,459 um2), 63,928 tap cells,
4,810 decap, 3,282 timing-repair buffers, 2,512 sequential, 28,069 multi-input
combinational. 103,649 instances total, of which ~34,400 are real logic.

## Refuted mechanisms

| hypothesis | how it was eliminated |
|---|---|
| memory ceiling / OOM | peak RSS 937 MiB against a 5.79 GiB cap |
| macro channel width 30 -> 245 um | met3/met4/met5 at 46/41/39% |
| met5 saturation | least-loaded layer at 39.36% |
| hold-repair netlist bloat | 3,900 buffers total, essentially no `dlygate` |
| feature_buffer broadcast nets | ~112,000 um of 12.2M, 1-2% |
| cell dispersion / die shrink | see D-025: capacity falls faster than demand |

## Deliberate acceptances

`FP_TAPCELL_DIST` stays at 7 (PDK default 13) and both macro halos stay at 20
(default 10) — see D-024. Changing them during a congestion investigation would
add variables; they are recorded as findings, not adjusted.
