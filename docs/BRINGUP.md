# Bring-up plan

There is no tape-out in this version (DEC-15). This page is the plan a first part would
follow, and the list of what has to exist before a tape-out.

## Before a tape-out

| Item | State in this version | Where |
|---|---|---|
| Pad ring, seal ring, ESD | none; the design is a block | DEC-15 |
| Caravel wrapper, top-level STA, shuttle precheck | not done | DEC-15 |
| Metal fill and minimum density | not run; maximum density 0 items | W-DENSITY |
| SRAM timing at SS and FF | estimate libraries; the SRAM was never characterized there | LIM-01 |
| Scan and memory BIST | not in this version | DEC-14, docs/REDESIGN.md |
| Clock domains | one clock; the host must share it, there is no CDC | DEC-18 |
| Reset | asynchronous assert, release through 2 flops; recovery and removal not timed; limits for the parent chip in docs/HOST_INTERFACE.md | W-RSTSYNC |
| Cold corner | Operation at -40 C and 1.60 V is not claimed: setup closes at 16.6 ns, and hold is -0.2849 ns with the host latency of the SDC | DEC-21 |

## Test inputs

- Images: the MNIST test set from scripts/get_mnist.sh, checked against four sha256 values.
- Weights: weights/hex, committed and hash-checked (docs/MODEL.md).
- Expected digit for each image: model/full_golden_model.py. The RTL matches it on 10,000 of 10,000 images, and it is right on 9,903 of them (rtl_regression_10k_s2b_2026-11-24).
- The host sequence and the register map: docs/HOST_INTERFACE.md.

## Pass criteria

A part passes at a given period and supply when, on every image run, done arrives, the digit equals the golden model's, and STATUS and RESULT read as docs/HOST_INTERFACE.md describes. With a host that keeps up, done arrives about 347,627 clocks after START (docs/ARCHITECTURE.md). A missing done, a wrong digit on any image, or a status value outside the register map is a fail.

## Order on the bench

1. Supply current with the clock stopped and rst high. The nom_tt estimate for leakage at 25 C is 0.2096 mW. The SRAMs make up 0.2094 mW of it, counted at twice the library value; the library gives 0.1047 mW for them (lowpower_case_s2b_2026-11-22).
2. Start the clock at 20 ns, duty cycle between 45 and 55 % (the range timed in sta_host_duty_s2b_2026-11-19). Hold rst high for 10 clocks with the clock running, a chosen length (docs/HOST_INTERFACE.md), then release it; the design leaves reset 2 clocks later.
3. Read 0x4, 0x0 and 0xC. All three should read 0, which shows the AXI read path works before anything else is tried.
4. Run image 0 by the host sequence. Expect done and digit 7.
5. Run the 10,000 test images and compare every digit with the golden model.
6. Measure supply current during a run against the simulated 41.159 mW average at nom_tt (activity_power_s2b_2026-11-18). The SRAM library sets 26.862 mW of it, a fixed energy per clock, so a lower reading is not by itself a fault.
7. Step the period down from 20 ns in 0.5 ns steps at 1.60, 1.80 and 1.95 V, and record the first failing period at each. Static timing puts zero setup slack at 14.7466 ns at max_ss (DEC-20). Operation at -40 C and 1.60 V is not claimed: setup closes at 16.6 ns, and hold is -0.2849 ns with the host latency of the SDC (DEC-21).

## When a part fails

Only busy, done and the digit can be read, so the only way to narrow down a failure is to change the conditions. No done: check that all 3,586 weight words were accepted, then look up the case in the misuse table of docs/HOST_INTERFACE.md, then reset and try again. Wrong digits on some images: lengthen the period and raise the supply; a failure that moves with them is timing. Wrong digits on every image at a long period: check the weight files against their hash and the pixel format before suspecting the silicon.
