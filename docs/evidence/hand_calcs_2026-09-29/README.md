# Hand calculations against the tools (run so_3660582, nom_tt)

- Clock switching power reproduced by hand as (clock wire C from the SPEF + clock sink pin C from the Liberty files) x V^2 x f, one full swing per cycle. The first attempt with wire C only was short by 1.8x: SPEF net totals hold wire capacitance only, and the missing part was the 3,034 sink pins.
- Elmore delay of one 2-pin net computed from its SPEF resistors and node capacitances plus the load pin capacitance, compared with OpenSTA's SDF interconnect delay (1 ps resolution).
- power__total in final/metrics.json is the max_ff_n40C_1v95 value, the highest of the 9 corners; nom_tt is lower. Quoted power always names its corner.
- Numbers: hand_calcs.txt, produced by hand_calcs.py from the run's own files.
