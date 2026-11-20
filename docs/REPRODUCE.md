# Reproducing the signed-off 19 ns database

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

OpenLane 2.3.10 runs synthesis as `yosys -y <script.py>`. On the machine that produced the signed-off database, `yosys` is `scripts/tools/yosys_docker_wrapper.sh`:

| Call | Runs | Used by |
|---|---|---|
| `yosys -y ...` | Yosys 0.46 (git sha1 e97731b9) in `ghcr.io/efabless/openlane2@sha256:37c3bd4ea0534a276cb2deb88d601044857bad2807b9bc5b36efe9d02c62624e` (tag 2.3.10) | OpenLane synthesis |
| any other call | the native Yosys in `YOSYS_NATIVE` (default `/usr/local/bin/yosys.orig`); 0.65+57 (9d0cdb855) on that machine | `scripts/install_formal_tools.sh` (EQY) and manual use |

Install once:

```bash
sudo mv /usr/local/bin/yosys /usr/local/bin/yosys.orig   # only if this is still the native binary
sudo install -m 755 scripts/tools/yosys_docker_wrapper.sh /usr/local/bin/yosys
docker pull ghcr.io/efabless/openlane2@sha256:37c3bd4ea0534a276cb2deb88d601044857bad2807b9bc5b36efe9d02c62624e
```

The container sees only paths under `$HOME`, plus `YOSYS_EXTRA_MOUNT` if set, so WORKDIR and the PDK must be under one of them.

`reproduce_19ns.sh` checks the route twice. Before the flow it runs one `yosys -y` probe and stops unless the output reports Yosys 0.46 (git sha1 e97731b9). After the flow it fails unless the synthesis step log shows the same version.

## Correction to three committed deps.txt files

`docs/evidence/repro_19ns_2026-10-12/deps.txt`, `docs/evidence/repro_19ns_divergence_2026-10-12/deps.txt` and `docs/evidence/repro_b455bb5_2026-10-07/chain/deps.txt` record `yosys version: Yosys 0.65+57`. That line came from `yosys -V`, which takes the native route. The same files record `/usr/local/bin/yosys` with sha16 a4be6f5448183e0b, which is the wrapper, so synthesis in those runs ran Yosys 0.46. All 24 synthesis logs found on that machine, the reproduction runs included, start with Yosys 0.46 (git sha1 e97731b9): `docs/evidence/yosys_route_2026-10-14/synth_versions.txt`. The evidence files stay as recorded.

## Known limit

The rebuild is not bit-identical: steps 01-33 match the signed-off run and the first difference is at CTS (step 34). See E1 in `docs/evidence/risk_register_checks_2026-10-12/RISK_REGISTER.md`.

## Continuous synthesis check

`.github/workflows/synth.yml` runs on every push and pull request. Checkout, the PDK cache and the artifact upload run on the runner; volare and OpenLane 2.3.10 run in the openlane2 image pinned by digest, through `docker run`, up to `Yosys.Synthesis`, with open_pdks 0fe599b2 fetched by volare and cached: `sky130_fd_sc_hd`, `sky130_sram_macros`, and `sky130_fd_io` (the PDK's OpenLane configuration names a file in it, so OpenLane will not start without it). `scripts/ci/check_synth.py` passes on 0 lint errors, 2,753 flip-flops, 11 SRAM macros and Yosys 0.46 (git sha1 e97731b9). The flip-flop count is for the current RTL; the signoff tag synthesizes to 2,715, which is the count in `docs/evidence/ci_synth_proof_2026-10-14`, where the same command passed on the signoff machine. GitHub run 39658578253 passed on the current RTL. The workflow does not run place and route, timing, DRC or LVS.

The image lints with its own Verilator, not the one on the signoff machine; `versions.txt` in that evidence folder gives both, and both report the same warnings and no errors on this RTL.

scripts/env_check.sh compares the installed tools, the PDK version and the Python packages with those of the s2b record and exits 1 on any difference.
