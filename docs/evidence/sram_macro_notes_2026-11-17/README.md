# SRAM macro notes: power definition and known issues

These notes cover sky130_sram_1kbyte_1rw1r_8x1024_8, the macro used for all 11 SRAMs. The liberty file in the PDK is checked against the upstream macro repository (check.txt, from check.sh), and the generator source is read at the version named in the macro's own log.

## Where the liberty numbers come from

The macro log in the upstream repository (efabless/sky130_sram_macros, commit ebfbf5775c8c, file sky130_sram_1kbyte_1rw1r_8x1024_8/sky130_sram_1kbyte_1rw1r_8x1024_8.log) shows OpenRAM v1.1.15 with "Analytical model enabled" (line 10) and "Characterization is disabled (using analytical delay models)" (line 39). Only the TT corner was written (line 354). Every timing and power number in the TT liberty comes from that analytical model; none was simulated in SPICE.

The same log reports "DRC Errors sky130_sram_1kbyte_1rw1r_8x1024_8 6" from the generator's Magic run (line 238), followed by "LVS matches" (line 250).

## What 9.389 pJ is

The liberty puts 9.389093 in rise_power and fall_power of every internal_power group on clk0 and clk1, for every when condition, including csb0 and csb1 high. OpenSTA reads these as energy per clock edge in the library units (1 pF x 1 V^2 = 1 pJ).

OpenRAM writes something else into those fields:

- elmore.py analytical_power (lines 95-106) returns the macro's dynamic power and converts it from nW to mW; the log prints "Dynamic Power: 9.389092559760003 mW" (line 357).
- elmore.py line 75 stores that one value for every power measurement of every port: read, write, and the disabled variants.
- lib.py add_clk_control_power (from line 523) writes read1/write1 power into rise_power and read0/write0 power into fall_power.
- The gate models compute power as C x V^2 x f with f = spice["default_event_frequency"] (pinv.py line 298, hierarchy_spice.py lines 536-549). The sky130 tech files in the current OpenRAM tree set it to 100 MHz (technology/sky130/tech/tech_configs/tech_custom_cell.py line 782). The 2021 tech file the macro was built with was not read.

So 9.389 is an average power in mW for a macro whose gates switch at an assumed 100 MHz. It is neither an energy per edge nor an energy per access. Read the model's own way, it is 93.89 pJ per 100 MHz event.

What STA does with it: 2 edges x 9.389093 = 18.78 pJ per port per cycle, 37.56 pJ per macro per cycle, 2.4230 mW per macro at 15.5 ns and 26.65 mW for 11 macros. The model's own reading would be 93.89 pJ per macro per event, 2.5 times what STA charges per cycle, before any question of real activity. The value is the same for selected and deselected ports, so chip-select gating cannot show up in a power report built on this liberty. The SRAM power figure is therefore a property of the liberty, not a measurement of the macro.

## Period and pulse width

elmore.py sets min_period = max clock-to-dout x 2 x 1.85 (lines 86-87), and lib.py writes min_pulse_width as half of it (line 499). With the 0.5085 ns worst analytical delay that gives 1.881 ns and 0.9405 ns, the values in the TT liberty. Both are formulas on the analytical delay, not measurements.

## Known issues

OpenRAM issues whose titles bear on this macro or this liberty (titles as listed on issues.ecosyste.ms on 17 Nov 2026; bodies not read):

- #192 RAM power does not change even when the chip select is disabled
- #157 Internal power is super large
- #242 Power estimation seems too high
- #223 Fix wire capacitance unit in sky130, gf180
- #158 timing against clock falling edge
- #217 LVS mismatch errors in SKY130 SRAM
- #220 LVS mismatch for some sky130 example SRAMs
- #195 SKY130 SRAM Module Simulated at Very High Frequencies?

The OpenRAM group's DAC 2023 Birds-of-a-Feather slides report, for their OR1 test chip (a 32-bit 1 kbit 1RW1R macro), a measured minimum read capture delay of 6.6 ns at 23 MHz, and say that "previous models underestimated setup/hold times due to internal clock skew". The slides do not name the process in the text read here, and the OR1 numbers include the test chip's I/O and routing.

A 2019 openram-dev-group thread on disabled-port power has the OpenRAM maintainer saying that with csb high only the input capture flops and leakage remain.

The issue tracker of efabless/sky130_sram_macros was not readable from this machine.

## What this means for the design

The s2b break-even from ../sram_breakeven_waivers_s2b_2026-11-17 is a dout arc of 2.6531 ns at SS. The liberty's 0.508 ns TT figure, its 0.103 / -0.056 ns setup and hold, and its 1.881 ns minimum period are all analytical. Only SPICE characterization of the macro, or silicon data for this exact configuration, can replace them.

## Links

- https://github.com/efabless/sky130_sram_macros (commit ebfbf5775c8cd433ad38a4d825e46c2275231511)
- https://github.com/VLSIDA/OpenRAM/tree/v1.1.15/compiler/characterizer (elmore.py, lib.py)
- https://github.com/VLSIDA/OpenRAM/blob/v1.1.15/compiler/pgates/pinv.py
- https://github.com/VLSIDA/OpenRAM/blob/v1.1.15/compiler/base/hierarchy_spice.py
- https://github.com/VLSIDA/OpenRAM/blob/main/technology/sky130/tech/tech_configs/tech_custom_cell.py
- https://github.com/VLSIDA/OpenRAM/issues/192 and issues 157, 158, 195, 217, 220, 223, 242
- https://open-source-eda-birds-of-a-feather.github.io/doc/slides_2023/Guthaus-DAC-BoaF-2023.pdf
- https://groups.google.com/a/ucsc.edu/g/openram-dev-group/c/xIH_pXhLqac
