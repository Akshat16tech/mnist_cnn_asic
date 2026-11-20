# Signoff checks of run so_9cb842f (run 7)

summary.txt lists the signoff metrics of run so_9cb842f (RC calibration, CTS_MAX_SLEW 0.5 with a clock source, PnR SDC fanout 14, clustering 13 at 100 um). KLayout DRC, LVS, XOR and route DRC are 0, and setup and hold are met at the three tt corners. All 220 max-slew violations are SRAM address pins against the 0.04 ns table limit; max cap is 0 and max fanout 2 (two fanout buffers driving 18 loads each); there are 47 antenna nets and 59 antenna pins.

This run predates the layout of record.
