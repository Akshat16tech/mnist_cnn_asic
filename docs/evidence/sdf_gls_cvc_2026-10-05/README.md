# SDF gate-level simulation of the signed-off netlist (2026-10-05)

Question: does the signed-off netlist (final/nl, sha256 ee64e1bf...) compute the right digit with
its real placed-and-routed delays, with every standard-cell timing check active, at max_ss and min_ff?
And can those checks fail at all?

## Answer

| Run (image 0, OSS-CVC, SDF from final/sdf) | Clock | Digit | X reads | Timing violations | Sim time |
|---|---|---|---|---|---|
| max_ss_100C_1v60 | 30 ns | 7 = golden (MATCH) | 0 | 0 | 631 s |
| min_ff_n40C_1v95 | 30 ns | 7 (MATCH) | 0 | 0 | 886 s |
| max_ss_100C_1v60, canary | 25 ns | 7 (MATCH) | 0 | 0 | 942 s |
| max_ss_100C_1v60, canary | 12 ns | stopped | - | 53,243 setup violations in 3 min | - |

All four runs finish the inference in 68,867 STATUS polls, the same count as the RTL. Results:
result.csv; logs: runs/.

## Why a different simulator

Icarus 11 (used for the earlier zero-delay gate-level runs) ignores $setup/$hold/$setuphold and has no
SDF INTERCONNECT; Verilator has no SDF. OSS-CVC (github.com/cambridgehackers/open-src-cvc, commit in
hashes.txt) was built from source (66 s) and used with a plain-Verilog host, tb_gls.v, that repeats the
AXI sequence of tb/test_top/test_real_mnist.py (pixels, start, 3,586 weight words, STATUS polling) at
the signed-off clock; inputs change 1 ns after a rising edge (inside the SDC input delay window), DUT
outputs are sampled 1 ns before the next edge.

## Four simulator limitations found and worked around (each reproduced on a toy, toys/)

1. CVC ignores the delayed reference/data arguments of $setuphold/$recrem. The sky130 sequential models
   clock their UDP from CLK_delayed/D_delayed, so with the shipped models a dfxtp_1 never changes
   (toys/sky130_toy: 0 Q events). patch_delayed.py writes a copy of sky130_fd_sc_hd.v that ties each
   *_delayed net to its port: 480 nets in 138 modules (hashes.txt). Same idea as Icarus's internal
   handling. The PDK file is not changed.
2. CVC's -v library reader misreads the UDP edge entries (0x)/(1x) of primitives.v; the same file
   compiles as a plain source.
3. CVC keeps `default_nettype none once seen in any file, so the netlist (88 implicit _NC nets on SRAM
   dout pins) must be compiled before primitives.v.
4. CVC's SDF reader rejects an escaped instance name followed by a bit-selected port, for example
   u_feat_buf\.g_sram\[0\]\.u_sram.addr1[5]: it looks for '[' with strrchr() without skipping escaped
   characters (src/v_sdf.c, chkcnv_sdfid). After that error it applies nothing more from the file,
   and it reports but does not count SDF errors, so the simulation runs without delays (first SDF
   attempt: attempts/sdf_escaped). ren_escaped.py renames the 22 escaped instance names (11 SRAM
   macros, 11 conb_1 tie cells) to plain names in copies of the netlist and of both SDF files (519
   references per SDF, 0 backslashes left; map.tsv).

With these, every SDF entry for standard cells is applied. The 2,340 remaining SDF errors are all
entries for cells with nothing to annotate (sdf_errors.txt):
- the SRAM macros (2,332): the behavioural model has no specify block, so SRAM SETUP/HOLD/WIDTH checks
  and the clk-to-dout IOPATH are not annotated;
- dfstp_1 RECOVERY/REMOVAL (2 entries each, printed twice): the model has one $recrem, which CVC does
  not match to separate RECOVERY and REMOVAL entries.
Also not applied: 94 INTERCONNECT entries whose source is a top-level input port (CVC warning 3106).

## Zero-delay simulation is not usable with these models

Without SDF, the patched specify-branch models have zero clock-to-Q. The same netlist, testbench and
image then end with digit X (rdata[3:0] = xxxx): the first flops that lose a known value only in this
run do so at 254,986 ns (a counter and a datapath register among them), 1,054 flops end X only in this
run, and there are 72,698 known-to-X events against
4,096 with the shipped models compiled -DFUNCTIONAL -DUNIT_DELAY=#1 (1 ns clock-to-Q), which give the
right digit (dbg/). With the max_ss SDF the same patched models give the right digit with 0 X reads.
The only change between the X run and the MATCH run is zero delay versus SDF delay, so the X is a
zero-delay ordering race, not a design or model fault. The exact racing flop pair was not traced.

## Why 25 ns did not fail and 12 ns did

STA rerun at max_ss under the simulation's conditions (sta/: Pack A read and link lines, the signoff
SDC with clock uncertainty 0 and OCV derate removed, propagated clock; the signoff settings reproduce
the signed-off worst setup slack, +1.446 ns, TNS 0):

| STA variant | Worst setup slack | TNS | Violating endpoints |
|---|---|---|---|
| 30 ns, signoff settings | +1.446 | 0 | 0 |
| 25 ns, signoff settings | -3.554 | -15.855 | 7 |
| 25 ns, simulation conditions | -1.528 | -4.946 | 4 (_42813_ to _42816_) |
| 30 ns, simulation conditions | +3.472 | 0 | 0 |
| 12 ns, simulation conditions | -14.528 | -476.669 | 188 |

The SDF carries no OCV derate: _40546_ CLK to Q falling is 0.612 ns in the SDF, 0.621 ns in STA without
derate and 0.652 ns with it.

Measured in the 25 ns simulation (arrmon.vh: latest change of D after the flop's own clock edge, whole
run): _42816_ 15.770 ns, _42815_ 15.504, _42814_ 15.643, _42813_ 15.891 ns, against about 24.74 ns
allowed (25 ns minus the SDF setup limit, 0.261 ns for _42816_). STA's worst path to _42816_ arrives
about 26.3 ns after that flop's clock (arrival 29.306 ns minus about 3.0 ns clock latency). Image 0
never drives this path anywhere near its static worst case, so at 25 ns there was nothing to catch.

The 12 ns canary fired at _41427_ (setup, D 146 ps short of the SDF limit of 290 ps). STA says that
endpoint meets 12 ns (+2.375 ns): its path starts at an SRAM read launched on the falling clock edge,
with the Liberty clk-to-dout arc of 0.424 ns. The SRAM behavioural model also reads on the falling edge
but drives dout after a fixed DELAY of 3 ns, 2.576 ns later. That predicts -0.20 ns at 12 ns (fires)
and about 18.45 ns D arrival at 25 ns; measured 18.354 ns. So the canary proves the checks fire with
SDF limits; the path it fired on is slower in simulation than in STA because of the SRAM model.

## Limits

- One image (0) per corner.
- SRAM pin timing is not checked in simulation; SRAM read delay is the model's 3 ns, not the Liberty
  value. SRAM timing stays with STA (TT library for the SRAM at all corners).
- Reset-synchronizer recovery/removal (dfstp_1) not checked; 94 input-port INTERCONNECT delays not applied.
- How CVC applies the negative HOLD values in the SDF was not measured.
- The netlist and SDF were simulated as renamed copies (map.tsv); the PDK cell library as a patched
  copy (patch_delayed.py); hashes of all originals and copies in hashes.txt.
