# Synthesis QoR

## Strategy Comparison

Three strategies were run to understand the area/timing tradeoff. The BALANCED run
without a blackboxed ROM produced 181K cells — nearly all of them mux trees from
Yosys expanding the combinational weight ROM. That run is invalid and shown here
only to document the root cause of BUG-004.

| Strategy | Area (um2)  | Cell Count | Notes                          |
|----------|-------------|------------|--------------------------------|
| AREA 0   | 4,863       | 581        | Smallest area                  |
| DELAY 1  | 5,414       | 768        | Used in FINAL_GDSII_1320       |
| BALANCED | 3,137,970   | 181,193    | ROM not blackboxed — invalid   |

DELAY 1 was selected for the final run because timing closure at 100 MHz on SKY130HD
is harder to recover than the ~550 um2 area difference. With the ROM blackboxed, both
valid strategies produce reasonable cell counts.

## Critical Path Post-Synthesis

The fsm_controller state register fanout is the longest combinational path. It drove
9+ buffer/mux stages in early runs with WNS of -7.95 ns. Fixed by set_max_fanout 8
in the SDC, which broke up the fanout tree and dropped arrival time to 2.139 ns.

## Cell Type Breakdown (DELAY 1, 768 cells)

DFF: ~15%, NAND/NOR: ~35%, MUX: ~8%, BUF/INV: ~20%, AOI/OAI: ~22%.
See docs/synthesis/cell_type_breakdown.png for the full distribution.

## Module Area Breakdown

Design is flattened post-synthesis so these numbers are estimated from RTL register
counts. The weight_rom contributes 0 synthesized cells because it is blackboxed —
the pre-fix run that synthesized it fully produced 181,193 cells, 99.7% of which
were ROM mux trees.

| Block           | Est. Cells | Est. Area (um2) |
|-----------------|------------|-----------------|
| fsm_controller  | ~180       | ~1,800          |
| conv_engine     | ~80        | ~800            |
| mac_unit        | ~160       | ~1,600          |
| fc_layer        | ~60        | ~600            |
| axi_lite_slave  | ~40        | ~400            |
| weight_rom      | 0          | 0 (blackboxed)  |
| rst_sync        | 4          | ~80             |
| buffers/fill    | ~30        | ~383            |
| Total           | ~554       | ~4,863          |
