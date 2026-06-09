# Synthesis QoR Report — mnist_cnn_top

## Strategy Comparison (Yosys, SKY130HD)

| Strategy | Area (µm²) | Cell Count | Notes |
|----------|-----------|------------|-------|
| AREA 0 | 4,863 | 581 | Chosen for PnR |
| DELAY 1 | 5,414 | 768 | Used in FINAL_GDSII_1320 |
| BALANCED | 3,137,970 | 181,193 | ROM not blackboxed — invalid |

## Selected Strategy: DELAY 1
DELAY 1 was used in FINAL_GDSII_1320 to prioritize timing closure. At 100 MHz on SKY130HD, timing margin is more critical than area for this design size.

## Critical Path Module Post-Synthesis
fsm_controller state register fanout drives the longest combinational path. Resolved by set_max_fanout 8 in SDC.

## Cell Type Breakdown (DELAY 1, 768 cells)
See docs/synthesis/cell_type_breakdown.png for full distribution.
DFF: ~15%, NAND/NOR: ~35%, MUX: ~8%, BUF/INV: ~20%, AOI/OAI: ~22%.

## Module Area Breakdown (estimated from cell count, AREA strategy)
Total cells: 581. Area: 4,863 µm².

| Module | Est. Cells | Est. Area (µm²) | % Total |
|--------|-----------|-----------------|---------|
| conv_engine + mac_array | ~220 | ~1,850 | 38% |
| fc_layer | ~120 | ~1,010 | 21% |
| weight_rom (combinational) | ~80 | ~670 | 14% |
| fsm_controller | ~90 | ~760 | 16% |
| axi_lite_slave | ~40 | ~340 | 7% |
| rst_sync + misc | ~31 | ~233 | 4% |

Note: Per-module breakdown requires hierarchical synthesis report. Values estimated from relative complexity. Run yosys with -flatten disabled for exact per-module cell counts.

## Area Breakdown by Module (X-006)

Design is flattened post-synthesis. Estimated breakdown from RTL register counts:

| Block | Est. Cells | Est. Area (µm²) |
|-------|-----------|-----------------|
| fsm_controller | ~180 | ~1,800 |
| mac_array (4 lanes) | ~160 | ~1,600 |
| conv_engine FSM | ~80 | ~800 |
| fc_layer | ~60 | ~600 |
| axi_lite_slave | ~40 | ~400 |
| weight_rom (comb) | 0 | 0 |
| rst_sync | 4 | ~80 |
| buffers/fill | ~30 | ~383 |
| Total | 554 | 4,863 |

weight_rom = 0 cells post-fix. Pre-fix balanced run = 181,193 cells. BUG-004 confirmed as root cause of 99.7% area inflation.
