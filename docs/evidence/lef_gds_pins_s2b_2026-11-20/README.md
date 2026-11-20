# LEF-to-GDS pin check on s2b

lefgds.py (KLayout batch: klayout -b -r lefgds.py with LEF and GDS in the environment) reads every PIN of the final block LEF, skips the power and ground pins, and for each signal pin requires, on the same metal layer, a GDS pin shape (datatype 16) overlapping the LEF rectangle and a text label (datatype 5) with the pin's name inside that rectangle. Layers met1 to met5 map to GDS layers 68 to 72. Input hashes are in inputs.txt.

Result (result.txt): 88 signal pins, 88 matched, 0 unmatched. The LEF has 90 pins in all (lef_pins_s2b_2026-11-19); the other two are the power pins.
