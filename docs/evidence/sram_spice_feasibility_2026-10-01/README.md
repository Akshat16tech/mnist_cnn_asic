# SRAM SPICE feasibility: one read arc on the full macro (2026-10-01)

Question: can ngspice on this laptop measure one SRAM timing arc on the PDK macro netlist, as a
first step to SS and FF libraries for sky130_sram_1kbyte_1rw1r_8x1024_8?

Setup: arc_tt.sp includes the macro's PDK SPICE netlist (14,076 lines, 9,457 subcircuit
instances, flattened by ngspice) and sky130.lib.spice at tt, 1.8 V, 25 C. All 52 ports are
driven or loaded (ports.txt); dout loads 0.0069 pF; 10 ns clock; two writes then reads;
.tran 5p 45n with three saved vectors. ngspice-36, one thread, run by run_arc.sh under
ulimit -v 3000000 (kB) and timeout 6 h, launched under the AC and keep-awake guard (guard/).

Result: no measurement. ngspice ran 11,887 s (16:26:06 to 19:44:13) and stopped with rc 1:
"malloc: Internal Error: can't allocate 6627 bytes" (arc_tt.log), i.e. at the 3,000,000 kB
address-space cap. Read from /proc during the run (terminal, not a file): VmSize 2,988,288 kB
and VmRSS 2,980,588 kB at 19:44, after resident memory had grown from about 669 MB at 2 min.
Memory grew with simulated time although only three vectors were saved. The batch log gives no
progress, so how far the 45 ns transient got is unknown.

Reading: a flat transient of the whole macro is not feasible here as set up. Two deck choices
made it worse: .tran 5p caps the time step at 5 ps over the whole run, and two write cycles
precede the read. The .meas lines count clock edges after TD (FALL=3 after 29 ns, FALL=4 after
39 ns) and the clock falls only at 30 and 40 ns after those points, so as written they would
likely not have triggered even on a finished run. A next deck needs edge counts that match
the clock, a larger step, stored data by .ic and a single read, and a cost probe first.

Not here: the generator that wrote arc_tt.sp from the port list was run inline and not saved;
ports.txt is its input.

Files: arc_tt.sp, ports.txt, run_arc.sh, result.csv, arc_tt.log, guard/ (guard, power-watch,
swap/disk watch and launcher logs), MANIFEST.sha256.
