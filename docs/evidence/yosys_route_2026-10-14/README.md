# Yosys route of the synthesis step, 2026-10-14

OpenLane 2.3.10 runs synthesis as `yosys -y`. The host wrapper sends those calls to Yosys 0.46 (git sha1 e97731b9) in the openlane2 2.3.10 image and every other call to the native Yosys.

- synth_versions.txt: the first Yosys version line of every */*-yosys-synthesis/yosys-synthesis.log under ~/scratch (paths relative to it).
- probe_yosys_y.out: output of `yosys -y` on a one-line script (pass) through the live wrapper.
- probe.txt: live and tracked wrapper hashes, the image digest, both version routes, and the yosys lines of the three committed deps.txt files.

Result: 24 synthesis logs, 24 of them Yosys 0.46 (git sha1 e97731b9).
