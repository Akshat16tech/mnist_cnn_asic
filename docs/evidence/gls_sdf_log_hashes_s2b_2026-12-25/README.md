# Hashes of the raw gate-level simulation logs, s2b

raw_logs.sha256 has the sha256 of 4,750 files in 8 run folders: every sim.log, compile.log, result.csv and xlist.txt. The files take 1.3 GB and are not in git. They are kept in gls_raw_logs.tar.gz (27 MB, sha256 fd5c36d33ef84d5d), and all 4,750 were the same after unpacking a copy of it.

sdf_errors_per_run.txt has the number of SDF errors in each compile.log that prints one. All 1,014 runs in s_v11b and the 14 in the two gls_s2b folders print 2,340. These are SDF entries that the simulator could not match: 2,332 on the SRAM model and 8 on the two reset flops (gls_sdf_checks_s2b_2026-12-04). In s_sramchk and s_sramcanary, 6 runs print 8 and 2 runs print 184. s_sample, s_rstcanary and s_v11u print no such line.
