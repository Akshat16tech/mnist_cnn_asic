# Minimum pulse width and SRAM clock-pin edges of s2b

STA with the flow inputs and the SDC of record at 9 corners (mpw.tcl): report_check_types -min_pulse_width -min_period, its -violators form, and the rise and fall arrival at the 22 SRAM clock pins.
Minimum pulse width: 0 violations at 9 corners; worst slack 6.5956 ns (max_ss_100C_1v60).
SRAM clock pins (22): fall arrival minus 7.75 ns minus rise arrival, all corners, -0.2138 to +0.0770 ns.
report_check_types printed no minimum period section; the libraries used define no min_period (grep counts in the commit of this folder).
table.txt: per corner the worst pulse-width pin and slack, and the range of fall minus rise at the SRAM clock pins. clkpins.txt: every pin at max_ss and max_ff.
The falling-edge SRAM read paths are timed with these arrivals because the clock is propagated, so duty_cycle_s2b_2026-11-17 already includes this difference.
