# Reproducing the layout of record

Two tags name this layout, signoff-15p5ns-s2b and signoff-15.5ns-2026-10-30, with the same GDS 1fcb24d6a591cd39, final netlist 23871c2910780f15 and RTL tree 568846fc. signoff-15p5ns-s2b is the reference: its message carries the sha256 of both SDC files and the slacks.

The layout of record, p119_final_t1550_s2b at 15.5 ns, is rebuilt in two stages: the flow with pnr/openlane/config_final_t1550.json, then the s2b post-route ECO and the resumed signoff with scripts/eco/p119_t1550/replay_s2b.sh. The rebuild that was checked is docs/evidence/rebuild_compare_s2b_2026-11-18 (its run script is r31_run.sh there). In outline:

```bash
git clone --branch stage2-axireg ~/mnist_cnn_asic ~/r31
git -C ~/r31 checkout --detach 5410baa
cd ~/r31
RUN_FLOW_CONFIG=$PWD/pnr/openlane/config_final_t1550.json bash scripts/run_flow.sh r31_flow
O=~/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550/43-openroad-resizertimingpostgrt
REPLAY_ORIG_DEF=$O/mnist_cnn_top.def REPLAY_ORIG_GUIDE=$O/after_grt.guide \
  bash scripts/eco/p119_t1550/replay_s2b.sh pnr/openlane/runs/r31_flow ~/r31_eco r31_s2b LIBS_REF
```

LIBS_REF is the sky130A/libs.ref folder of open_pdks 0fe599b2. At 5410baa replay_s2b.sh does not check the tools; the version on the current branch runs scripts/env_check.sh first. REPLAY_ORIG_DEF and REPLAY_ORIG_GUIDE are optional; without them the step-43 DEF and guide are not compared. Exit codes: 0 done, 2 usage, paths or manifest, 4 a name row differs, 5 tier 1 with a different count line, 7 a different ECO summary.

Result of the checked rebuild: the netlists, ODB, DEF, SDC and nom_tt timing library are byte-identical to the record. What differs is the dates in the nom SPEF, the nom_tt SDF and the GDS, the two-letter prefix that the stream-out gives the 156 SRAM sub-cells, and 1 of 289 metrics, the average VSS drop at nom_tt. The PDN step (step 20) can write a different DEF on the same inputs unless PYTHONHASHSEED is fixed, so compare that DEF first: in the record its sha256 starts with 09bc866b (rebuild_compare_s2b_2026-11-28/README.md:21). No rebuild was done on a second machine (README.md:28 there). To check a new rebuild against the record, run `bash ~/mnist_cnn_asic/scripts/eco/p119_t1550/verify_replay.sh pnr/openlane/runs/r31_s2b ~/r31_eco` in ~/r31; the script is newer than 5410baa, so it is called from the main clone.

5410baa is the commit the checked rebuild used (rebuild_compare_s2b_2026-11-18/README.md:3), and its scripts/eco/p119_t1550/MANIFEST.tsv matches the files, 18 of 18. Later commits changed more than documents. In rtl/mac/mac_array.v, scripts/eco/margin_scan.sh and scripts/eco/p119_t1550/p119h_v1.sh only comments changed. replay_s2b.sh gained the tool check, MANIFEST.tsv got new hashes, and one message in scripts/eco/post_route_insert.tcl names a moved document. scripts/eco/repro_compare.py was added, and four trial configs and one pin order file were removed from pnr/openlane. Do not check out the tag instead: at signoff-15p5ns-s2b three files do not match the tag's own scripts/eco/p119_t1550/MANIFEST.tsv, so replay_s2b.sh stops there with exit code 2. Commit 57d8dc7 of 2026-11-28 corrected the manifest on the branch.

The tools and the Yosys route are the ones listed in the 19 ns part below.

## Continuous synthesis check

`.github/workflows/synth.yml` runs on every push and pull request. Checkout, the PDK cache and the artifact upload run on the runner; volare and OpenLane 2.3.10 run in the openlane2 image pinned by digest, through `docker run`, up to `Yosys.Synthesis`, with open_pdks 0fe599b2 fetched by volare and cached: `sky130_fd_sc_hd`, `sky130_sram_macros`, and `sky130_fd_io` (the PDK's OpenLane configuration names a file in it, so OpenLane will not start without it). `scripts/ci/check_synth.py` passes on 0 lint errors, 2,753 flip-flops, 11 SRAM macros and Yosys 0.46 (git sha1 e97731b9). The flip-flop count is for the current RTL; the 19 ns signoff tag synthesizes to 2,715, which is the count in `docs/evidence/ci_synth_proof_2026-10-14`, where the same command passed on the signoff machine. D-070 records run 39658578253 as passed on GitHub on 2026-10-22. The RTL changed after that run (875d372 on 2026-10-24, 0c99b5e on 2026-10-27) and the workflow on 2026-12-05 (dce0c19). It has not run since; the repo has no remote now. The workflow does not run place and route, timing, DRC or LVS.

The image lints with its own Verilator, not the one on the signoff machine; `versions.txt` in that evidence folder gives both, and both report the same warnings and no errors on this RTL.

scripts/env_check.sh compares the installed tools, the PDK version and the Python packages with those of the s2b record and exits 1 on any difference.

# Reproducing the 19 ns layout p63_19ns_eco, tag signoff-19ns-2026-10-15

`bash scripts/reproduce_19ns.sh WORKDIR` clones the HEAD of the checkout it runs from into WORKDIR, runs the full flow at 19 ns, applies the post-route ECO, runs signoff and compares the result with the committed p63_19ns_eco evidence. The header of the script lists the stages and the environment variables. WORKDIR must not exist, and the run takes hours.

Run it from the signoff tag, not from the current branch. The branch has the AXI slave fix (d06d506, DECISIONS.md DEC-13), which changes the netlist, so the flow on the branch HEAD cannot match the signed-off layout:

```bash
git worktree add ../mnist_19ns signoff-19ns-2026-10-15
cd ../mnist_19ns
bash scripts/reproduce_19ns.sh ~/repro_19ns
```

The script checks that the clone's HEAD equals the checkout's HEAD and stops if it does not. On the tag the ECO inputs are in scripts/eco/strike2b; on the branch the same files are in scripts/eco/eco_19ns.

## Tools the script expects

- OpenLane 2.3.10 (Python package) with open_pdks 0fe599b2 under volare (`PDK_ROOT`), or the sky130A folder in `REPRO_PDK_DIR`.
- Python 3.10 with the packages pinned in requirements.lock; `python3 scripts/check_python_env.py requirements.lock` lists any that differ and exits 1.
- Magic 8.3.489, enforced by `scripts/magic_pin.sh`.
- Docker with the openlane2 2.3.10 image, for synthesis (next section).

The script writes the tools it found to `WORKDIR/deps.txt`.

## Yosys: one command, two routes

OpenLane 2.3.10 runs synthesis as `yosys -y <script.py>`. On the machine that produced the signed-off database, `yosys` is `env/yosys_docker_wrapper.sh`:

| Call | Runs | Used by |
|---|---|---|
| `yosys -y ...` | Yosys 0.46 (git sha1 e97731b9) in `ghcr.io/efabless/openlane2@sha256:37c3bd4ea0534a276cb2deb88d601044857bad2807b9bc5b36efe9d02c62624e` (tag 2.3.10) | OpenLane synthesis |
| any other call | the native Yosys in `YOSYS_NATIVE` (default `/usr/local/bin/yosys.orig`); 0.65+57 (9d0cdb855) on that machine | `env/install_formal_tools.sh` (EQY) and manual use |

Install once:

```bash
sudo mv /usr/local/bin/yosys /usr/local/bin/yosys.orig   # only if this is still the native binary
sudo install -m 755 env/yosys_docker_wrapper.sh /usr/local/bin/yosys
docker pull ghcr.io/efabless/openlane2@sha256:37c3bd4ea0534a276cb2deb88d601044857bad2807b9bc5b36efe9d02c62624e
```

The container sees only paths under `$HOME`, plus `YOSYS_EXTRA_MOUNT` if set, so WORKDIR and the PDK must be under one of them.

`reproduce_19ns.sh` checks the route twice. Before the flow it runs one `yosys -y` probe and stops unless the output reports Yosys 0.46 (git sha1 e97731b9). After the flow it fails unless the synthesis step log shows the same version.

## Correction to three committed deps.txt files

`docs/evidence/repro_19ns_2026-10-12/deps.txt`, `docs/evidence/repro_19ns_divergence_2026-10-12/deps.txt` and `docs/evidence/repro_b455bb5_2026-10-07/chain/deps.txt` record `yosys version: Yosys 0.65+57`. That line came from `yosys -V`, which takes the native route. The same files record `/usr/local/bin/yosys` with sha16 a4be6f5448183e0b, which is the wrapper, so synthesis in those runs ran Yosys 0.46. All 24 synthesis logs found on that machine, the reproduction runs included, start with Yosys 0.46 (git sha1 e97731b9): `docs/evidence/yosys_route_2026-10-14/synth_versions.txt`. The evidence files stay as recorded.

## Known limit

The rebuild of 12 October is not bit-identical: steps 01-33 match the signed-off run and the first difference is at CTS (step 34). See E1 in `docs/evidence/risk_register_checks_2026-10-12/RISK_REGISTER.md`. The rebuild from the tag on 21 November has all 18 corner slacks equal, and 2 of 291 metrics differ (repro_19ns_tag_2026-11-21).
