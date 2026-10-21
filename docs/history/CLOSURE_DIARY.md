# Closure diary

> History file: numbers belong to the run or date they name and are not current. Current floorplan: docs/FLOORPLAN.md; current signoff: p63_19ns_eco at 19 ns (docs/evidence/signoff_audit_2026-10-13).

One entry per plan phase: what was believed, what was run, what the numbers said and what
was chosen. Every number in the tables cites a tracked file; ledger rows are in
forensics/ledger.csv under the run names shown.

## Phase 3: floorplan experiments to a clean global route (2026-09-24 to 2026-09-26)

### Starting point

The nine-macro design (netlist cb9a875a) had never passed global routing. Run
fp_base_707e3eb stopped in GlobalRouting with GRT-0118, and a 5-iteration global-route
probe of its placement left 35,759 overflow, 19,265 of it on met2
(docs/evidence/grt_probe_fp_base_2026-09-25/grt_probe.log).

Three settings the plan lists were restored to defaults, not tuned: global-route layer
adjustments 0.99 on li1 and 0.3 on the metals, tap-cell distance 13, and antenna repair
on with heuristic diodes off. The run that closes this phase shows all three in its
resolved configuration (run p3_die2200_7178e6d).

### Hypothesis

Congestion came from placement density and the floorplan and could be removed without
changing the RTL.

### Runs

| Chain | Netlist | Points | Result | Evidence |
|---|---|---|---|---|
| 1 | cb9a875a, 9 macros, die 2,200 | density 62 (control), 55, 40 | overflow 35,567 / 48,352 / 32,216; 10,558 / 17,071 / 11,294 of it over macro footprints | docs/evidence/floorplan_2026-09-25/src/sweep1_d63dda5.log |
| 2 | cb9a875a | die 2,400 and 2,600, density 40 | overflow 26,019 and 7,955; demand at 2,600 946,802 | docs/evidence/floorplan_2026-09-25/src/sweep2_2481a71.log |
| 3 | cb9a875a | die 2,800 probe | rejected; no number quoted (see gaps) | run sw_die2800_15e10e6 |
| 4 | a44935c1, 11 macros, die 2,600 | weight banks FN and N | overflow 0; demand 198,214 (FN) and 197,899 (N); FN kept on timing | docs/evidence/weights_sram_2026-09-26/src/sweep4_chain.log |
| 5 | a44935c1 | die 2,200, 2,300, 2,400 (2,600 from chain 4) | overflow 0 at all; demand 183,820 / 187,229 / 189,669 | docs/evidence/floorplan_2026-09-26/src/sweep5_chain.log |
| 8, 9 | 027c3a48 (final RTL) | 2,200 ring, 2,100 ring, 2,100 grid | overflow 0 at all; demand 188,574 / 190,649 / 190,502 | docs/evidence/floorplan_2026-09-26/decision_die2200.md |
| 10 | 027c3a48 | 2,200 ring, feature bank 7 moved down one row | PDN-0110 0 | docs/evidence/floorplan_2026-09-26/src/chain10.log |
| 11 | 027c3a48 | chain 10 plus nom_tt in RSZ_CORNERS | identical to chain 10 | docs/evidence/floorplan_2026-09-26/src/chain11.log |

### What the numbers said

1. Density moved overflow by 9.4% at best (35,567 at density 62 to 32,216 at density 40),
   and density 55 made it worse.
2. Die area was the lever on nine macros: 32,216 at 2,200, 26,019 at 2,400, 7,955 at
   2,600. None reached 0.
3. So the hypothesis failed for the nine-macro design: floorplan changes alone did not
   route it. The fix was an RTL change driven by these numbers, moving the weights from a
   synthesized ROM into two SRAM macros (DECISIONS.md DEC-02). At die 2,600 global-route
   demand fell from 946,802 to 198,214 and overflow from 7,955 to 0.
4. With 11 macros the smallest die routed best: demand 183,820 at 2,200 against 198,214 at
   2,600, all at overflow 0. Going below 2,200 on the final netlist raised demand by about
   1% and made the power grid and antenna results worse (decision_die2200.md).

### Winner

Die 2,200 x 2,200 um, macros in a ring, weight banks FN in the right column
(pnr/openlane/config_w11_die2200_fn.json at 7178e6d). Run p3_die2200_7178e6d, through
STAMidPNR-3 at nom_tt_025C_1v80 with estimated wire RC (docs/evidence/floorplan_2026-09-26/src/chain10.log):

| Measure | Value |
|---|---|
| Global-route overflow | 0 |
| Demand / wirelength | 188,251 / 1,799,589 um |
| Nets longer than 1,100 um | 40, 6.75% of demand (exit: below 15%) |
| Antenna nets before / after repair | 175 / 7, 475 diodes |
| PDN-0110 | 0 |
| Setup / hold worst slack | 11.6466 ns / 0.133685 ns |
| Utilization, macros plus cells | 0.551237 |

### PDN fix

Chain 8 had one PDN-0110, a missing met4 to met5 via under feature bank 7. The met4 straps
stop 9.68 and 10.6 um from a macro edge, and a strap that ends partway into a same-net met5
strap gets no via. Moving bank 7 up one row (9592db9) produced nine VSS misses and was
reverted (0c39d19); moving it down one row to y 1136.96 (7178e6d) cleared it with the
smallest macro gap unchanged at 72.32 um.

### Gaps and open items

- The chain 3 log was not kept. The die 2,800 run folder and its ledger row exist, but its
  probe result is in no tracked file, so this entry quotes no number for it and claims no
  cause.
- Run fp_core_2f62814, a floorplan-only margin check, has netlist 3667bf22 rather than
  cb9a875a; it ran before the pin_2f62814 netlist check. The difference is not investigated.
- A fanout check on the density 40 design found no signal net above 17 terminals; its
  output was not committed.
- 228 max-slew violations on SRAM address pins and 20 max-fanout violations remain, fix
  scheduled in signoff (docs/evidence/floorplan_2026-09-26/sram_slew_open_issue.md).
- All timing is TT only. Guide density maps (docs/evidence/floorplan_2026-09-26/) show
  routing demand, not overflow.
