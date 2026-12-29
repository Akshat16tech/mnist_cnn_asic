# docs/history

Files the design no longer uses, kept because DECISIONS.md, DEBUG_JOURNAL.md, evidence
folders or old commit messages point at them by path. Nothing here is built, run or
tested. Numbers in these files belong to the run or date they name; current results
are in docs/RESULTS.md.

| Path | What it is | Why it is kept |
|---|---|---|
| RESULTS_2026-09-07.md, RESULTS_2026-09-24.md | Earlier versions of docs/RESULTS.md | Superseded; linked from older entries |
| HARNESS_2026-09-06.md | Earlier version of docs/HARNESS.md, now docs/VERIFICATION.md | Superseded; linked from older entries |
| FINDINGS.md | The routing investigation of 2026-08-30, revised 2026-09-06: 28 runs, seven refuted mechanisms, the checker-masking audit | Moved from docs/ on 2026-10-22; DECISIONS.md DEC-02 and evidence folders cite it |
| CLOSURE_DIARY.md | The floorplan phase of 2026-09-24 to 2026-09-26: runs, numbers and the die-size choice | Moved from docs/ on 2026-10-22; docs/FLOORPLAN.md and pnr/openlane/README.md point here |
| sim_top_results_2026-08-11.json | Results of the old sim_top harness, before the weights moved to SRAM | Moved from sim/ on 2026-10-22; DEBUG_JOURNAL.md quotes its cycle count |
| SDC_HISTORY.md | Full text of both SDC files before their comments were shortened on 2026-10-08, with sha256 before and after | Moved from docs/ on 2026-10-22; docs/CONSTRAINTS.md and the SDC headers point here |
| accuracy_report_2026-07-27.txt | The 99.02 % INT8 report on weights that changed on 2026-08-05 | DECISIONS.md REF-05 |
| rtl/weight_rom.v, model/gen_weight_rom.py | The weight ROM in logic and its generator, before the weights moved to SRAM | DECISIONS.md DEC-02 |
| pnr/config_die2400.json, pnr/config_die2600.json | Flow configs from the die-size runs of the 9-macro to 11-macro change | DEC-02 and LIM-06 measurements |
| tb/test_single_image_trace.py | Single-image trace test from before the SRAM weights | DEBUG_JOURNAL.md D-008 and D-014 run it |
| stale_tb_2026-09/ | test_conv and test_fc as they were before 2026-09. They drive ports that no longer exist | DECISIONS.md DEC-10; both engines have new tests in tb/ |
| figures_19ns/ | 14 figures of the 19 ns layout p63_19ns_eco, and the scripts of the C figures and of L9 to L18 | Moved from docs/figures on 2026-12-23; docs/DECISIONS.md points here |
| FLOORPLAN_19ns.md, RESULTS_19ns_p63.md, WAIVERS_19ns.md | The pages of the 19 ns layout p63_19ns_eco | Its record; docs/WAIVERS.md points here |
| commit_hashes.md, commit_map.tsv | Old and new commit hashes of the history rewrite of 17 November 2026 | Evidence files quote old hashes |
| archive/ | Flow configs and SDCs of finished experiments | archive/README.md names the runs |
