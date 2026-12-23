# Idle power and the low-power case on the s2b layout (2026-11-21)

Question: what does the block draw with the clock running and no inference, and how much of that could clock gating or stopping the clock remove? The final netlist has no clock-gating cells (0 sky130_fd_sc_hd__dlclkp or sdlclkp in final/nl/mnist_cnn_top.nl.v).

Method: idle.tcl is the report_power setup of activity_power_s2b_2026-11-18 (nom_tt_025C_1v80 libraries, nom SPEF, SDC of record, propagated clocks) with every non-clock net and every input held at activity 0, so only the clock tree and the clock pins of flops and SRAMs switch. idle.log is the output.

Result (idle.log):

| Group | Idle mW | Share |
|---|---|---|
| Macro (11 SRAMs) | 26.862 | 67.71 % |
| Sequential | 7.042 | 17.7 % |
| Clock | 5.771 | 14.5 % |
| Combinational | 0.0001 | 0.0 % |
| Total | 39.674 | 100 % |

- Idle is 96.39 % of the 41.1591 mW average over an inference (activity_power_phases_s2b_2026-11-21). Data switching adds only about 1.5 mW.
- Clock and sequential power together are 12.812 mW, 32.29 % of idle. That includes the clock tree branches to the SRAM clock pins, so it is a ceiling for what gating the flop clocks could save.
- Leakage of all cells is 0.2095 mW, almost all of it in the SRAMs; the standard cells leak 0.228 uW. Stopping the clock would leave 0.528 % of idle power.
- The 26.862 mW of macro power is the SRAM liberty charging internal power on every clock edge whatever the chip select, the same figure as in every activity window. Whether the real macros draw it with chip select off is not measured.

Not covered: a gated design (that is an RTL change), SRAM power with chip select off, and idle power at other corners.
