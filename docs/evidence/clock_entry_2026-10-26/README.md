# Clock pin above the CTS root (D-074)

Evidence for D-074. p98_19ns_ring_c40h10_clk43 moves the clk pin to slot 43 of the north edge, above the CTS root buffer. p89_19ns_ring_c40h10 is the same config with clk in slot 1, and p90_19ns_ring_c40h10_ant is p89 h10 after the antenna ECO.

base_p89_p90/ (scripts/clock_base.py, 2026-10-25) has the clock arrivals of p89 h10 and p90, before and after the antenna ECO on the same tree.

p98pre/ (scripts/clk21_cmp.py) is standalone STA of p89 h10 and p98 at all 9 corners, each checked against the flow's own worst setup and hold slack. It holds the arrival at every clock sink (.sinks) and the worst input-port setup and hold paths (.insetup, .inhold).

levels/ (scripts/clock_levels.py) lists the worst input-port hold and setup path per corner, read from the p98pre reports.

levels2/ (scripts/clock_levels2.py) is the first try at arrivals on the clock buffer pins. get_property arrival_max_rise on a clkbuf pin made OpenROAD dump core because timing had not been updated yet. The log is kept.

levels3/ (scripts/clock_levels3.py) has the arrival at the input of every clock buffer by tree level at max_ss. The root, level and leaf numbers in D-074 come from here.

Each *.txt is the summary its script printed. The scripts write to fixed paths under the home directory and are kept as they ran.
