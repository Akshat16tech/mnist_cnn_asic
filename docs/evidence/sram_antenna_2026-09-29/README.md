# SRAM input-net antenna check (N3 finding, closed)

- The vendor SRAM LEF has no ANTENNA statements, so check_antennas skips nets whose only gates are SRAM input pins: 290 of 328 SRAM-input nets in run 8 (so_3660582), none with a diode.
- Gate area behind each SRAM input, traced through the macro SPICE: 0.600 um2 (data, address, control, wmask), 0.222 um2 (clk0, clk1); no internal diodes (sram_gate_area.txt).
- src/sram_antenna_check.tcl annotates those areas on the SRAM master through OpenDB and re-runs check_antennas on run 8's final ODB: base 64 (equal to the flow), annotated 64 (out/run.log.txt).
- Positive control (src/antenna_control.tcl): clknet_5_0__leaf_clk, the longest SRAM-only net (1,135 um met2), is unchecked before annotation (out/control_before.rpt) and checked after (out/control_after.rpt): met3 side-area ratio 177.28 vs 3,872.32 required.
- Result: no hidden antenna violation on SRAM inputs. The annotation is now in scripts/eco/antenna_post_route.tcl so the final antenna count includes these nets. WAIVERS.md W-ANT.
