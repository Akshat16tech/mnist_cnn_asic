# Reset pulse width on the RTL

Hold rst high for at least 8.33 ns. That is the longest SET_B minimum pulse width in the ss_100C_1v60 library for the two reset flops, at a 5 ns input transition (sky130_fd_sc_hd__ss_100C_1v60.lib:55051 and 55411). The RTL runs here have no pulse-width check, so the shorter pulses show the logic only.

Icarus 11.0, clock 15.5 ns: rst pulses of 0.5, 5, 14, 15.5, 31, 46.5, 124 and 155 ns, each starting 1 ns after a rising clock edge. All 8 put the design in idle, also the 3 that end before the next clock edge, because rst sets the synchroniser flops directly. Without a pulse the design is not in idle, so the test can fail (result.csv).
