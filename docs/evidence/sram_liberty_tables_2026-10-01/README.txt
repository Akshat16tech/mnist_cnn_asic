SRAM Liberty table shapes, sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib (open_pdks 0fe599b2, sha256 7cd70c91074a336d3ca9182237be49e1f3339fba293381fd8153f7e2e95b2a89; the only SRAM Liberty in pnr/openlane/config.json).

tables_8x1024_8_TT.txt is the output of dump_lib_tables.py on that file.

Findings:
1. Constraint tables are indexed by pin slew and clock slew at 0.00125, 0.005, 0.04 ns only.
2. Every setup_rising table (14) is 0.103 ns at all 9 points and every hold_rising table (14) is -0.056 ns at all 9 points. STA therefore applies these constants at any input slew; past 0.04 ns there is no data, not a sloped extrapolation.
3. Clock-to-dout (cell_rise, cell_fall) is 0.363 / 0.392 / 0.508 ns along output load (0.0017 to 0.0276 pF) and identical across clock slew. The load axis is the only sloped table; dout loads above 0.0276 pF are extrapolated (not assessed here).
4. max_transition 0.04 ns is set only on addr0, addr1 and wmask0; other pins fall back to default_max_transition 0.5 ns.
