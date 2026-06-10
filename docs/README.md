# Documentation Index

This folder contains all design documentation for the MNIST CNN ASIC project.

## Signoff Summary

GDS built from submission/mnist_cnn_top.synthesis_preroute.v, run FINAL_GDSII_1320,
date 2026-06-03. WNS: 0.00 ns, TNS: 0.00 ns, DRC: 0 violations, LVS: 0 errors.

## Document Map

| File                    | Contents                                          |
|-------------------------|---------------------------------------------------|
| DESIGN_SPEC.md          | Architecture, datapath, interface, results        |
| TIMING_ANALYSIS.md      | Critical path, corner analysis, Fmax sweep        |
| SYNTHESIS_QOR.md        | Strategy comparison, cell counts, area breakdown  |
| PDN_ANALYSIS.md         | Power grid config, IR drop, antenna, fill cells   |
| PNR_FLOW.md             | OpenLANE config rationale, iteration history      |
| QUANTIZATION.md         | PTQ methodology, per-layer accuracy, scales       |
| REGISTER_MAP.md         | AXI4-Lite register map and usage sequence         |
| CDC_LINT.md             | Clock domain analysis, Verilator lint results     |
| RESULTS.md              | Full signoff metrics in one place                 |
| CHANGELOG.md            | PnR run history, 14 iterations                   |
| verification_summary.md | Testbench pass/fail summary, 23/23 tests          |
| testbench_debug_log.md  | Per-testbench debug narrative                     |
| sensitivity_table.md    | Per-layer quantization sensitivity                |
| design_comparison.md    | Pipelined vs naive baseline comparison            |
| signoff/                | Raw signoff reports: timing, DRC, LVS, PDN, power |
| layout/                 | Layout screenshots and annotated images           |
| waveforms/              | Simulation waveform captures                      |
| synthesis/              | Synthesis graphs and schematics                   |
| timing/                 | Timing charts and slack histograms                |
| ml/                     | ML pipeline diagrams and quantization plots       |
