# Floorplan adopted for the next implementation phase (2026-10-06)

Decision (user): the trial floorplan becomes the floorplan of record. pnr/openlane/config.json now takes the MACROS placement and orientations and the pin file (all 88 IO on the west edge) of pnr/openlane/config_p4trial.json; nothing else in the config changes. Trial evidence: docs/evidence/floorplan_trial_flipped_srams_2026-10-06 (D-061, D-062).

Comparison like for like: both columns are the same flow step (56-openroad-stapostpnr, after routing, before any ECO), baseline so_ef854d9 against the trial p4trial_r2. The signed-off numbers (so_ef854d9_eco2) include two ECO passes and are not used here.

| corner | setup base | setup new | hold base | hold new |
|---|---|---|---|---|
| max_ff_n40C_1v95 | 11.437 | 11.550 | 0.095 | 0.138 |
| max_ss_100C_1v60 | 1.671 | 2.263 | 0.498 | 0.770 |
| max_tt_025C_1v80 | 10.084 | 10.324 | 0.161 | 0.248 |
| min_ff_n40C_1v95 | 11.563 | 11.708 | 0.123 | 0.126 |
| min_ss_100C_1v60 | 2.656 | 3.180 | 0.628 | 0.907 |
| min_tt_025C_1v80 | 10.219 | 10.477 | 0.244 | 0.350 |
| nom_ff_n40C_1v95 | 11.504 | 11.631 | 0.128 | 0.134 |
| nom_ss_100C_1v60 | 2.167 | 2.756 | 0.568 | 0.830 |
| nom_tt_025C_1v80 | 10.155 | 10.405 | 0.207 | 0.293 |

| item | baseline | adopted |
|---|---|---|
| din distinct-net length (um) | 49569 | 33093 (33.2 % down) |
| all macro signal nets | 100 % | -26.6 % |
| IO net length | as signed off | +338 um (all ports west) |
| antenna violating nets / pins | 41 / 50 | 33 / 42 |
| max-slew violations | 230 | 229 |
| SRAM address pins above 0.077 ns at max_ss, worst | 216 of 220, 0.34 ns (signoff database) | 219 of 220, 0.43 ns |
| signoff checks (Magic 8.3.489 GDS) | XOR 0, DRC 0, LVS clean | XOR 0, DRC 0, LVS clean |

Limits stated with the decision:

- The macro move and the IO move ran together in one run; their separate effects are not measured. The placement model's split is an estimate only.
- Carry-over to the next RTL revision is unverified until the list of SRAM ports whose drivers change is known.
- SRAM address slew is worse on this floorplan and is the next repair item: per-pin slew against 0.077 ns at max_ss and the driver-to-pin distance of each pin come first.

Files: README.md (this record), config_diff.txt (config.json before and after), MANIFEST.sha256.
