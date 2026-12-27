# Slack before and after the ECO, and the size of single effects, s2b

The values are read from existing run files, and no tool was run for this folder. inputs.sha256 names each file.

## The ECO, by corner

p119_final_t1550 is the layout before the ECO and p119_final_t1550_s2b the layout of record. Worst slack in ns, from final/metrics.json of both runs.

| Corner | Setup before | Setup after | Change | Hold before | Hold after | Change |
|---|---|---|---|---|---|---|
| max_ss_100C_1v60 | 0.8120 | 0.7534 | -0.0586 | 0.2803 | 0.1748 | -0.1055 |
| nom_ss_100C_1v60 | 0.9718 | 0.9968 | +0.0250 | 0.3966 | 0.3236 | -0.0730 |
| min_ss_100C_1v60 | 0.8675 | 0.8889 | +0.0214 | 0.5056 | 0.4419 | -0.0637 |
| max_tt_025C_1v80 | 3.6760 | 3.7417 | +0.0656 | 0.2815 | 0.2639 | -0.0176 |
| nom_tt_025C_1v80 | 3.6044 | 3.6474 | +0.0430 | 0.2917 | 0.2793 | -0.0124 |
| min_tt_025C_1v80 | 3.5357 | 3.5722 | +0.0365 | 0.2850 | 0.2709 | -0.0140 |
| max_ff_n40C_1v95 | 4.3992 | 4.4578 | +0.0587 | 0.0617 | 0.0643 | +0.0026 |
| nom_ff_n40C_1v95 | 4.3443 | 4.3836 | +0.0393 | 0.0726 | 0.0705 | -0.0021 |
| min_ff_n40C_1v95 | 4.2934 | 4.3267 | +0.0333 | 0.0804 | 0.0649 | -0.0155 |

Every corner closes before and after. Setup falls at max_ss and rises at the other eight corners. Hold falls at eight corners and rises at max_ff.

## Single effects

| Effect | Corner | Setup, ns | Hold, ns |
|---|---|---|---|
| coupling x0.0 | max_ss_100C_1v60 | 0.8916 | 0.4845 |
| coupling x2.0 | max_ss_100C_1v60 | -0.7838 | -0.1283 |
| coupling x0.0 | max_ff_n40C_1v95 | 4.3443 | 0.0021 |
| coupling x2.0 | max_ff_n40C_1v95 | 4.5656 | 0.0137 |
| cold corner, SDC of record | ss_n40C_1v60 | -1.0869 | -0.2849 |
| cold corner, host on the cold tree | ss_n40C_1v60 | -1.0869 | 0.8136 |
| host latency measured again | max_ss_100C_1v60 | 0.7534 | 0.1852 |

The rows change this against the layout of record: all coupling capacitance times 0 or 2 (si_coupling_s2b_2026-11-19), the cell library at -40 C and 1.60 V, first with the host clock of the SDC and then with one measured on the cold tree (cold_host_model_s2b_2026-11-20), or the host clock latency measured again on this layout (vclk_host_s2b_2026-11-17). Operation at -40 C and 1.60 V is not claimed (docs/DECISIONS.md, DEC-21).

Files: eco_by_corner.tsv, single_effects.tsv with the source of each row, inputs.sha256.
