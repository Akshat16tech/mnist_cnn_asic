Floorplan analysis of run fp_base_707e3eb (netlist cb9a875a), made 2026-09-25.

overflow_bands.txt: scripts/congestion_bands.py on the 5-iteration GRT congestion report kept at ~/mnist_cnn_archive/grt_probe_2026-09-25/grt_probe_congestion.rpt (sha256 in ../grt_probe_fp_base_2026-09-25/summary.txt) and ../grt_probe_fp_base_2026-09-25/macros.txt. Depth is the distance from the center of an overflow box to the nearest edge of the macro under it. The over-macro total equals the halo 0 line of ../grt_probe_fp_base_2026-09-25/split.txt.

pin_map.txt: scripts/fp_pin_map.py on the SRAM LEF and the step-36 DEF, paths and sha256 on its first two lines ($PDK_ROOT is ~/OpenLane/pdks). A pin side is the macro edge nearest the first port rectangle of the pin. Connected pins are the SRAM instance pins named in the DEF NETS section. An IO pin is behind a macro when its position along the die edge falls inside a macro within 50 um of that edge. IO counts include the VDD and VSS supply pins: 88 signal pins plus 2.

Per-layer overflow is in ../grt_probe_fp_base_2026-09-25/grt_probe.log, lines 46 to 55.
