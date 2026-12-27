# Static IR drop with the activity of one image window, s2b

The layout of record at ff_n40C_1v95, 1.95 V, max SPEF and the 210 supply sources of ir_em_s2b_210_2026-11-28, with OpenROAD. The run reports power with the default activity first, then reads the VCD of image 1 in the conv2 window and solves VDD and VSS. The VCD is the one behind the 40.839 mW at nom_tt of power_checks_s2b_2026-12-15.

| Activity | Power, mW | SRAMs, mW | Worst VDD, mV | Worst VSS, mV | Sum, mV |
|---|---|---|---|---|---|
| default, drops from ir_em_s2b_210_2026-11-28 | 52.68 | 26.862 | 1.99 | 2.00 | 3.99 |
| image 1, conv2 window | 43.39 | 26.862 | 1.36 | 1.37 | 2.73 |

The default activity repeats the 52.6824 mW of the record, and the VCD changes the total, so the activity was read. Both error reports are empty.

## Limits

- One window of one image. It is not a worst case.
- Static. The dynamic drop stays open (W-IR in docs/WAIVERS.md).
- The drops are read from the log and rounded to 0.01 mV. Seven runs of the record gave 1.959 to 2.001 mV on VSS, a spread of 0.04 mV. This run was made once.
- The activity comes from a simulation with max_ss delays. The SRAM power is the TT library, the one with power data.

Files: ir_vcd.tcl is the script, ir_vcd.log its log, run.time the time and memory, inputs.sha256 the inputs. The VCD and the voltage files are not in git; external.sha256 has the hashes of the voltage files.
