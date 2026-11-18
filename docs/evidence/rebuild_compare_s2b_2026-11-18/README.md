# Fresh-clone rebuild of s2b compared with the record

The repository was cloned from branch stage2-axireg at 5410baa into a new folder, the flow was run with pnr/openlane/config_final_t1550.json, then scripts/eco/p119_t1550/replay_s2b.sh and the resume (r31_run.sh, run_r31.out). prediction.txt was written before the launch (sha256 prefix 081b44a9e4ec2784).

- Step-43 odb sha equal to 766918bb6af7921f, step-43 DEF byte-identical to the 10-29 DEF, guides identical: replay tier 1 (tier.txt).
- ECO summary lines differing from the 10-29 run: 0. Antenna 0 after the ECO.
- In final/, the netlist (23871c2910780f15), powered netlist, odb (ed0ce8b332ab6f4a), DEF (be593eb9765b4790), SDC and nom_tt timing lib are byte-identical (final_sha_cmp.txt).
- The nom SPEF and the nom_tt SDF each differ in one line, the date (spef_cmp.txt, sdf_cmp.txt).
- The GDS sha differs (1fcb24d6a591cd39 against 65d6351537fd2afc) and still differs with the 408 date records zeroed (gds_nodate.txt). The stream-out gives the 156 SRAM sub-cells a two-letter prefix that changes per run, UZ in the record and UP in the rebuild (recdiff.txt). With dates zeroed and that prefix removed, 0 of 8,601,864 records differ (noprefix2.txt, gds_cmp_noprefix2.py). No geometry record differs, so a layout XOR is empty and the four PDN windows in the prediction carry no difference.
- metrics.json: 288 of 289 keys equal. The exception is the average VSS drop at nom_tt, 3.20151 against 3.2445 uV (metrics_cmp.txt). Setup +0.7534 ns at max_ss, hold +0.0643 ns at max_ff, KLayout DRC 0 and antenna 0 in both.

Equivalence, Magic DRC and LVS were not rerun on the rebuild. They carry over because the netlist, odb and GDS geometry are identical.
