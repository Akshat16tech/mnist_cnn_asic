# SRAM antenna check on the final s2b database

## Gate area on the SRAM pins

The vendor LEF sky130_sram_1kbyte_1rw1r_8x1024_8.lef (sha256 21335003e08e9bde) has no ANTENNA lines. scripts/eco/antenna_post_route.tcl (commit 8bcb367) adds a gate area to every SRAM input pin in the database: 0.222 um2 on clk0 and clk1, 0.6 um2 on the other inputs. The values come from the macro SPICE (docs/evidence/sram_antenna_2026-09-29).

ant5.log reads runs/p119_final_t1550_s2b/final/odb and finds 32 inputs at 0.6 um2, 2 at 0.222 um2, 16 outputs with no gate area, 11 SRAM instances. ant4.log prints the values for addr0[0], clk0 and din0[0], with inv_2/A at 0.495 um2 as a control.

## GDS spot check

gds/x.tcl extracts the PDK SRAM GDS flat with Magic (143104 devices). gds/gate.py adds W times L of every device whose gate is on a pin net. In gds/gate.txt clk0 has 0.222, clk1 0.222, addr0[0] 0.6, din0[0] 0.6, csb0 0.6, web0 0.6, wmask0[0] 0.6 um2, two devices on each pin. These match the values in the database.

## Antenna check

ant.tcl reads the final odb and runs check_antennas, which reports 0 net violations and 0 pin violations (ant.log). ant6.log counts 339 signal nets whose only gates are SRAM pins, 2 of them with a diode. The older count of 290 was taken on run 8.

## Limits

The gate area is held in the database only. A rebuild that reads the vendor LEF and leaves out antenna_post_route.tcl loses it, and check_antennas then skips those 339 nets. W-ANT in docs/WAIVERS.md still describes the state before the annotation.
