# Tools

Every tool the record was built and checked with, its version, what it does here and where the version is pinned or checked. scripts/env_check.sh compares the installed versions with this list's pinned ones and exits 1 on any difference.

| Tool | Version | Used for | Pinned or checked in |
|---|---|---|---|
| OpenLane 2 | 2.3.10, image ghcr.io/efabless/openlane2 sha256:37c3bd4ea0534a276cb2deb88d601044857bad2807b9bc5b36efe9d02c62624e | the flow, RTL to GDS | scripts/run_flow.sh, .github/workflows/synth.yml |
| Yosys (inside OpenLane) | 0.46 (e97731b9dda9) | synthesis | the OpenLane image, scripts/env_check.sh |
| Yosys (native) | 0.65+57 (9d0cdb855) | EQY, formal, cut-point proofs, yosys-abc | docs/REPRODUCE.md, env/install_formal_tools.sh |
| OpenROAD | ad808fd83c0766ab5e0401381d56d485e92b2845 | place and route, STA, power, IR and EM, pin access | scripts/env_check.sh |
| Magic | 8.3.489 | DRC, extraction | scripts/magic_pin.sh, scripts/env_check.sh |
| Netgen | 1.5.322 | LVS | scripts/env_check.sh |
| KLayout | 0.29.8 | DRC, XOR | scripts/env_check.sh |
| Verilator | 5.048 | lint, RTL simulation for cocotb | scripts/env_check.sh, .github/workflows/unit_tests.yml |
| Icarus Verilog | 11.0 | 4-state RTL runs, unit-delay gate-level runs (DECISIONS.md REF-06) | .github/workflows/unit_tests.yml (apt) |
| OSS-CVC | 7.00b, built from source at 1c5e043 | SDF gate-level simulation | docs/evidence/activity_power_s2b_2026-11-18/sim/env_ren.sh |
| cocotb | 2.0.1 | testbenches | requirements.lock, .github/workflows/unit_tests.yml |
| SymbiYosys | 0.65 | AXI slave formal proof | scripts/env_check.sh |
| EQY | v0.68-2 (4a72eb9) | RTL to netlist equivalence | env/install_formal_tools.sh |
| z3 | 4.8.12 | SMT solver for SymbiYosys | |
| Python | 3.10.12 (CI uses 3.12) | scripts, golden model | requirements.lock |
| sky130 PDK | open_pdks 0fe599b2afb6708d281543108caf8310912f54af, through volare | cells, SRAM macros, rules | scripts/env_check.sh |

Tools with no pin in the last column are checked only by the version printed here.

## Rule files

Rule files behind the checks and the extraction, with the first 16 hex digits of their sha256. All but the last are in libs.tech of sky130A, PDK 0fe599b2. Full hashes, with those of the layout files, are in docs/evidence/layout_record_s2b_2026-12-24.

| File | Used for | sha256 (first 16) |
|---|---|---|
| klayout/drc/sky130A_mr.drc | KLayout DRC in the flow | 6cbb73fc445eae75 |
| klayout/drc/sky130A.lydrc | KLayout DRC with the SRAMs included | 81cf4f998fc6fb69 |
| magic/sky130A.tech | Magic DRC and extraction | 3129815ae08ff4e4 |
| netgen/sky130A_setup.tcl | LVS | 7a33f3f54fab57a9 |
| openlane/rules.openrcx.sky130A.nom.calibre | parasitic extraction, nom corners | 0b0678968a3d8665 |
| openlane/rules.openrcx.sky130A.min.calibre | parasitic extraction, min corners | b11177d33b33878c |
| openlane/rules.openrcx.sky130A.max.calibre | parasitic extraction, max corners | 008ce6e4867fa9a6 |
| pnr/openlane/sky130A.magicrc, in this repo | Magic start-up file | ce50490502f4142c |

## Per evidence folder

docs/tools_by_folder.csv lists evidence folders with the date each was added and each tool version its own files state; scripts/report/tools_by_folder.py rebuilds it. It was last rebuilt on 2026-11-22 (d730b05) with 231 folders, 73 of them stating at least one version. On 2026-12-23 docs/evidence has 295 folders.

Versions outside the table above:
- Magic 8.3.621: magic_orientation_S_2026-09-27, prboundary_rootcause_2026-10-02 and floorplan_trial_flipped_srams_2026-10-06, all from before Magic was pinned to 8.3.489 (D-062); the last folder names both versions.
- Verilator 5.018: ci_synth_proof_2026-10-14, the CI runner, next to 5.048 on this machine.

A folder that states no version was produced with the tools installed on this machine on its date. Magic is 8.3.489 from the pin (D-062) on, and since scripts/env_check.sh any other version of the set stops the run.

## Commit of an evidence folder

    git log --diff-filter=A --format='%h %ad' --date=short -- docs/evidence/FOLDER

prints the commit that added the folder; drop --diff-filter=A to list every commit that changed it.
