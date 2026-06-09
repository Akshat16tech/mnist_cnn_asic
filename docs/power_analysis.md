# Power Analysis — mnist_cnn_top

No post-route power report was extracted in FINAL_GDSII_1320 (RUN_IRDROP_REPORT was 0).

## SKY130HD Estimated Per-Block Power (100 MHz, 1.8V)

| Block | Cell Count (est.) | Activity | Est. Dynamic Power |
|-------|------------------|----------|-------------------|
| MAC array (4 lanes) | ~8,000 | High (every cycle) | ~4.0 mW |
| Weight ROM (comb) | ~18,000 | High (every cycle) | ~3.5 mW |
| Conv FSM | ~1,500 | Medium | ~0.5 mW |
| FC layer | ~3,000 | Medium | ~1.0 mW |
| AXI slave | ~500 | Low (idle mostly) | ~0.1 mW |
| Buffers/clock tree | ~2,000 | High | ~1.5 mW |
| Total (estimated) | ~33,000 | — | ~10.6 mW |

Estimates based on sky130_fd_sc_hd typical switching at 100 MHz.
To extract actual numbers: set RUN_IRDROP_REPORT=1 in config.json and re-run OpenLANE signoff stage.

## To Extract Real Power
cd ~/OpenLane
./flow.tcl -design mnist_cnn_top -from irdrop
