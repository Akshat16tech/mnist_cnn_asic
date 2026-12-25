# Selected cycles of the 22 SRAM ports, per controller state

The SRAM library charges 9.389093 pJ per clock edge on every port, selected or not (lowpower_case_s2b_2026-11-22). This run counts how many port cycles are selected.

Method: phase_probe.v counts the clocks in which each port has its chip select active, in RTL simulation with Icarus, images 0 and 340. The RTL is the tree of tag signoff-15p5ns-s2b (568846fc4e874b8c). Compile and run lines are run_p.sh of fsm_phase_clocks_s2b_2026-11-21, with its testbench. ports_run.sh checks first that every signal the probe reads is declared.

Checks: both digits match, 0 X reads, 0 SHADOW MISMATCH lines, 14,344 weight writes and 784 image writes (before start), 347,627 clocks from LOAD to ARGMAX as in activity_power_phases_s2b_2026-11-21. The counts are the same for both images.

| Ports | Number | Selected port cycles |
|---|---|---|
| feature buffer, write | 8 | 9,128 |
| feature buffer, read | 8 | 58,858 |
| weight buffer, write | 2 | 14,344 |
| weight buffer, read | 2 | 695,252 |
| image buffer, write | 1 | 0 |
| image buffer, read | 1 | 13,520 |
| all | 22 | 791,102 |

791,102 of 7,647,794 port cycles are selected, 10.3 %. The weight buffer reads in every clock except when it writes the word being read (weight_buffer.v:46), which happens 2 times.

| State | Clocks | Selected port cycles |
|---|---|---|
| LOAD | 2,449 | 6,120 |
| CONV1 | 95,992 | 211,734 |
| POOL1 | 5,414 | 17,595 |
| CONV2 | 217,316 | 475,286 |
| POOL2 | 1,606 | 5,219 |
| FC1 | 24,369 | 73,752 |
| FC2 | 470 | 1,374 |
| ARGMAX | 11 | 22 |

| SRAM internal energy, start to done | uJ |
|---|---|
| every port charged in every clock, as the library does | 143.6117 |
| only selected ports charged | 14.8555 |

The second figure assumes that a port that is not selected costs nothing. The library has no lower value for that state, so it is a lower bound of this energy model, not a measured saving.

FC1 lasts 24,369 clocks and reads the feature buffer in 12,800 of them. The weight channel was ready without a word from the host in 0 clocks of the whole inference.

ports_*.txt hold the raw counts, totals_*.txt the sums by ports.awk, inputs.sha256 the inputs.
