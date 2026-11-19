# Clock uncertainty basis of the s2b SDC

The signoff SDC syn/constraints_t1550.sdc and the host-model SDCs in io_budget_host_s2b_2026-11-17/sdc set:

set_clock_uncertainty -setup 0.5  [get_clocks clk]
set_clock_uncertainty -hold  0.25 [get_clocks clk]
set_clock_transition  0.15        [get_clocks clk]

The block has no clock source of its own and no measured jitter, so both values are stated assumptions, split as below (ns).

| Term | Setup | Hold |
|---|---|---|
| Clock jitter | 0.10 | 0.05 |
| Margin | 0.40 | 0.20 |
| Total | 0.50 | 0.25 |

Period jitter does not change a same-edge hold check, so the 0.05 ns hold term works as extra margin.

The same values apply before and after CTS. The header of the signoff SDC says the PnR copy, syn/constraints_pnr_t1550.sdc, differs only in set_max_transition and set_max_fanout. After CTS the clock is propagated, so skew comes from the tree and is not part of the uncertainty. CLOCK_UNCERTAINTY_CONSTRAINT in the run's resolved.json is 0.5 as well.

Other margins and what each one covers:

| Item | Value | Covers |
|---|---|---|
| set_timing_derate -early / -late | 0.95 / 1.05, CRPR on | on-chip variation of cell and net delay; cost in derate_crpr_s2b_2026-11-18 |
| PL_RESIZER_SETUP_SLACK_MARGIN / HOLD | 0.05 / 0.1 | repair target during placement |
| GRT_RESIZER_SETUP_SLACK_MARGIN / HOLD | 0.025 / 0.15 | repair target after global routing |

The resizer margins only make the flow repair paths past zero slack. Signoff STA does not subtract them, so they are not counted twice with the uncertainty, and the derate is the only term for on-chip variation.

The comments at the top of the signoff SDC still describe the 19 ns period and the 19 ns input budget. The file is frozen, so the comments stay as they are and this note records the values in use.
