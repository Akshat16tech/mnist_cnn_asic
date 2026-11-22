# Randomized host with AXI timing skew (s2b RTL)

`test_random_host.py` drives the full design like a host: random pixel write order, random gaps
and 6 random stalls of 1 to 199 clocks in the 3,586-word weight stream, random polling and a
random choice of reset between images. `test_random_host_skew.py` swaps its AXI helpers for ones
that send AW first, W first or both together (1 to 6 clocks apart), hold BREADY low 0 to 5 clocks
and hold RREADY low 0 to 5 clocks, sampling each channel's handshake on its own.

50 images, RH_SEED 1, RH_SKEW_SEED 7: PASS, every RTL digit equal to the INT8 model
(`mismatches=[]`), 2,898 s. `run_excerpt.txt` has one RANDHOST and one SKEW line per image; the
SKEW counters are cumulative (writes by order, BREADY and RREADY delays, weight beats).
