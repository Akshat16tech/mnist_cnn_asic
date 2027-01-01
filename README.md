# MNIST digit classifier ASIC in sky130

A CNN accelerator that reads a 28x28 handwritten digit and returns 0 to 9, taken from RTL to a signed-off layout in sky130 with open-source tools. I built it to practice block-level physical design on a design with real macros: 11 SRAMs, a shared MAC datapath and an AXI4-Lite host port.

![s2b layout with the 11 SRAMs labelled](docs/figures/10_physical_verification/01_img_gds_labelled_s2b.png)

## Headline numbers

| | Value | Source |
|---|---|---|
| Clock | 15.5 ns at the 9 PDK corners, TNS 0 | [RESULTS.md](docs/RESULTS.md) |
| Worst slack | setup +0.7534 ns (max_ss), hold +0.0643 ns (max_ff), 5 % derate with CRPR | [timing](docs/flow/08_timing.md) |
| Die and cells | 11 SRAM macros in a ring; 47,448 standard cells | [FLOORPLAN.md](docs/FLOORPLAN.md), [RESULTS.md](docs/RESULTS.md) |
| Physical checks | route DRC, KLayout DRC (flow deck), Magic DRC, XOR and antenna each 0; LVS matches | [physical checks](docs/flow/10_physical_verification.md) |
| Function | RTL gives the INT8 model's digit on 10,000 of 10,000 test images; routed netlist with SDF on 500 of 500 | [simulation](docs/flow/11_gate_level_sim.md) |
| Accuracy | 99.03 % on 10,000 test images | [accuracy_fp32_10k_2026-10-28](docs/evidence/accuracy_fp32_10k_2026-10-28) |

## How it works

```
AXI4-Lite host --> axi_lite_slave --> image_buffer (1 SRAM) --> conv_engine <--> feature_buffer (8 SRAMs)
       |                                                          ^       |
       +-- weight words --> weight_buffer (2 SRAMs, 2 KB window) --+--> fc_layer <--+--> pooling
                                                                          |
                                                              argmax --> result register
```

The host writes 784 pixels, starts the run, then streams 14,344 weight bytes through a 2 KB window. Five MAC units do the arithmetic, and each layer's result is rescaled with a multiply and a shift instead of a divider. Registers and sequence: [HOST_INTERFACE.md](docs/HOST_INTERFACE.md).

## The problems that shaped it

- Weights held in logic never finished routing. Moving them to two SRAM banks took global-route overflow from 35,759 to 0 ([DECISIONS.md](docs/DECISIONS.md)).
- At 19 ns a 3x4 macro grid met timing on a 2,200 um die, but smaller dies failed hold. A ring of SRAMs around the logic met both ([floorplan](docs/flow/03_floorplan.md)).
- OpenLane's checkers skipped corners outside their name pattern: a run with 24 hold violations passed ([upstream note](docs/upstream/openlane_checker_corner_wildcards.md)).
- The AXI slave dropped a write when AW and W came in different cycles. The layout of record has the fix.
- Magic from 8.3.606 on drew the GDS boundary at twice the die; the flow is pinned to 8.3.489 ([PROBLEMS_SOLVED.md](docs/journal/PROBLEMS_SOLVED.md)).

## What is still open

Each of these is measured and written down. Full list, highest risk first: [OVERVIEW.md](OVERVIEW.md#known-limits).

- With all coupling capacitance doubled at max_ss as a crosstalk bound, setup is -0.7838 ns ([timing](docs/flow/08_timing.md)).
- At -40 C and 1.60 V, outside the 9 corners, setup is -1.0869 ns; that corner is not claimed ([timing](docs/flow/08_timing.md)).
- All 220 SRAM address pins exceed the vendor's 0.04 ns slew table, worst 0.0689 ns ([timing](docs/flow/08_timing.md)).
- SRAM timing at SS and FF is scaled from the TT library, not characterised.

## Where to go next

- [OVERVIEW.md](OVERVIEW.md): the full technical summary, every result with its source.
- [docs/gdsii_package](docs/gdsii_package): one page per flow stage, with the failed and passed attempts, tool views, figures and 3D layer views.
- [RESULTS.md](docs/RESULTS.md), [DECISIONS.md](docs/DECISIONS.md), [WAIVERS.md](docs/WAIVERS.md), [REPRODUCE.md](docs/REPRODUCE.md).

Tools: OpenLane 2.3.10, sky130A, open_pdks 0fe599b2, OpenROAD, OpenSTA, Yosys, Magic 8.3.489, KLayout and Netgen. On GitHub, the formal, synthesis-check and unit-tests workflows pass.
