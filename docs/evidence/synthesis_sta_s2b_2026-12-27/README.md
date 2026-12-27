# Timing of the synthesis netlist at three corners, and two synthesis settings, s2b

All numbers are from before placement: ideal clocks, no wires, no high-fanout net buffered by the flow. They are not signoff results.

## The netlist of record at three corners

OpenSTA 2.6.0 on the synthesis netlist a0bf2e0802fbd65d with syn/constraints_pnr_t1550.sdc (a7b78bbe71e38e75), the file that step 12 of p119_final_t1550 read. Each corner first repeats the setup and hold of step 12, and stops if it does not.

| | nom_ss_100C_1v60 | nom_tt_025C_1v80 | nom_ff_n40C_1v95 |
|---|---|---|---|
| Worst setup, ns | -22.6414 | -12.8133 | -4.2208 |
| Worst hold, ns | 0.4235 | 0.0958 | -0.0207 |
| Setup into _29726_, ns | -6.7655 | 3.1289 | 7.4413 |
| Setup into _29804_, ns | -22.6414 | -11.8066 | -3.8338 |
| Setup into _29279_, ns | -14.2520 | -10.2558 | -2.6200 |
| Hold into _29364_, ns | 1.0074 | 0.3904 | 0.1583 |
| Hold into _29361_, ns | 1.0518 | 0.4020 | 0.1708 |
| Total power, mW | 35.576 | 37.868 | 39.680 |

Net _11016_ has 1,461 pins, one driver and 1,460 loads. The worst setup path at nom_ss goes through it, from the reset flop _29162_.

## Two settings

The flow ran again to step 12 with one key added to config_final_t1550.json and the same RTL.

| Key added | Netlist | Instances | Area, um2 | Setup at nom_ss, ns | Setup TNS, ns | Worst path |
|---|---|---|---|---|---|---|
| none, the run of record | a0bf2e08 | 17,316 | 200,353.4 | -22.6414 | -28,313.4 | reset, 1,460 loads on an inv_2 |
| SYNTH_SIZING | e852098d | 17,316 | 200,436.0 | -4.8941 | -2,381.1 | reset, 1,460 loads on an inv_16 |
| SYNTH_ABC_BUFFERING | dc8525d7 | 17,756 | 202,960.9 | -3.8782 | -84.6 | from _30323_, 347 loads |

At nom_tt and nom_ff both settings meet setup. Hold is the same in all three runs. With the reset held at 0 the run of record has -6.4627 ns at nom_ss (prelayout_timing_s2b_2026-12-25), so most of the change is on the reset net, which the flow buffers after placement in any case.

Decision: no full flow for this release. It would replace the layout of record. SYNTH_ABC_BUFFERING is the candidate for the next revision (docs/REDESIGN.md).

## Files

synth.tcl and the three logs are the timing run, inputs.sha256 its inputs. trials.txt has the netlist hashes and slacks of the two settings, path_*.txt the worst setup path of each run. The run folders are not in git.
