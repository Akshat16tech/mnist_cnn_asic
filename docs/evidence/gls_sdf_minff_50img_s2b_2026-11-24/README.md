# SDF gate-level simulation at min_ff, 50 images (s2b)

Final netlist with the signoff SDF of min_ff_n40C_1v95 (hashes in `inputs.sha256`), OSS-CVC,
15.5 ns clock, `+define+FV=0`, images 1 to 50. Same bench and runner as
gls_sdf_50img_s2b_2026-11-23 (max_ss) with the corner changed (`scripts/v11c.sh`,
`scripts/run_gls3.sh`).

Result (`excerpts/result_minff.csv`, `excerpts/run_lines.txt`): 50 of 50 images MATCH the
expected digit, x_reads 0, 0 timing violations; mean simulation time 1,266.42 s per image.

Runs (`excerpts/guard_lines.txt`): image 1 alone first, then images 2 to 22 and 26 to 46 on two
guards, both stopped by their 8 h cap while images 23 and 47 were simulating. Their partial
folders are kept as `*_killed_cap0720` (`excerpts/killed_cap0720.txt`, no RESULT line in
either). Images 23 to 25 and 47 to 50 then ran on one guard.
