# CI synthesis proof, 2026-10-14

The command in .github/workflows/synth.yml, run on the signoff laptop in the openlane2 image pinned by digest, with open_pdks 0fe599b2 fetched by volare.

- try1_fetch.log: first fetch (sky130_fd_sc_hd, sky130_sram_macros). OpenLane then refused to start: the PDK OpenLane config names libs.ref/sky130_fd_io/verilog/sky130_ef_io.v (try1_openlane_error.txt).
- try2_s1687.log, try2_fetch.log: second fetch with sky130_fd_io added; every library tree equals the local PDK (TREE lines). The synthesis in that run stopped at the lint checker because the command went through `bash -c`, which removed the quotes of the VERILOG_DEFINES paths (try2_synth_quoting.log).
- synth_pass.log, lint/, synthesis/: the same command with the arguments passed to docker directly, as the workflow does. Lint warnings: 443; lint errors 0.
- check_synth.txt: scripts/ci/check_synth.py on that run: RESULT PASS
- versions.txt: tools inside the image and on the host. The image lints with Verilator 5.018, the signoff run used Verilator 5.048; both report the same warning count on this RTL.

Not covered: the run on GitHub itself (needs the push), place and route, timing, DRC, LVS.
