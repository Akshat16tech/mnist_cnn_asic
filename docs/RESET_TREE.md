# Reset Distribution

## Design intent

`rst` is asynchronous and is synchronised by a two-flop `rst_sync`
before any functional use. The synchronised output `rst_synced`
originally fanned out to ~1,370 flip-flops across the full die
(BUG-003), giving an unbounded, placement-dependent reset-removal skew.

## What was done

Nine manually instantiated buffers split the reset by functional domain:

| Buffer instance | Cell | Drives |
|---|---|---|
| `u_rstbuf_axi` | `buf_4` | AXI-Lite slave |
| `u_rstbuf_fsm` | `buf_4` | FSM controller |
| `u_rstbuf_bload` | `buf_4` | Bias preloader |
| `u_rstbuf_imgbuf` | `buf_4` | Image buffer |
| `u_rstbuf_featbuf` | `buf_4` | Feature buffer |
| `u_rstbuf_conv` | `buf_16` | Conv engine (heaviest load) |
| `u_rstbuf_pooltot` | `buf_4` | Pool total logic |
| `u_rstbuf_maxpool` | `buf_4` | Max-pool accumulator |
| `u_rstbuf_fc` | `buf_4` | FC layer |

`rst_conv` uses `buf_16` because the conv engine carries the heaviest
reset fanout. All others use `buf_4`. This is a deliberate drive-strength
sizing decision based on downstream load inspection.

## Why manual rather than repair_design

`repair_design` optimises area and timing on a net it treats like any
other. It has no concept of reset-domain grouping, so it produces a tree
whose branch boundaries do not align with functional boundaries. Aligning
them manually makes reset-removal skew per-domain and reason-about-able.

## Honest limitation

**CORRECTED 2026-09-08. The original text below was wrong on both counts.**

Original: *"The skew this was intended to control was never constrained or
measured. There is no set_max_delay on the reset paths, so STA does not
bound reset-removal skew... Recommended next step: constrain the reset tree
explicitly with set_max_delay from rst_sync/Q to each u_rstbuf_*/A."*

### There is no reset-removal check to bound

`sky130_fd_sc_hd` has no reset flip-flop. Synthesis mapped every sequential
element to `dfxtp_2` (2,510) and `dfstp_2` (2) -- a plain D flop and a
set flop. Neither is a reset flop, and `dfxtp_2` has no reset pin at all.
    pnr/openlane/runs/RUN_2026-08-29_00-51-54/06-yosys-synthesis/reports/stat.rpt

Every synchronous reset became a MUX ON THE DATA PATH. `rst_conv` appears
at 123 sites in the netlist as `.A`, `.B`, `.B1` inputs to `and2`, `nor2`,
`a21o` and similar cells -- ordinary combinational logic.
    pnr/openlane/runs/RUN_2026-08-29_00-51-54/06-yosys-synthesis/mnist_cnn_top.nl.v

Recovery and removal checks apply to asynchronous set/reset pins. There are
none. So there is no reset-removal skew for STA to bound, and no
`set_max_delay` would create one.

### The tree IS timed, and is timed today

`rst_synced`, `rst_conv` and `rst_axi` appear on 887 of the lines in the
1,000 reported setup paths.
    pnr/openlane/runs/RUN_2026-08-29_00-51-54/44-openroad-stamidpnr-3/max.rpt

`rst_synced` is never a Startpoint -- the reset signal enters mid-path as a
mux select, and STA times the whole path from its real launching flop to
its capture flop under the 30 ns period.

Worst path traversing `rst_conv`: **slack +23.325 ns (MET)**.

### Why set_max_delay was the wrong fix

The disabled block in `syn/constraints.sdc` proposed
`set_max_delay 2.0 -from rst_synced -to u_rstbuf_*/A`. All seven surviving
buffers take `.A(rst_synced)` -- the same net. That constraint measures the
wire delay from a net to its own loads: one segment, already inside a timed
path. It would bind, report a number, and that number would not be reset
skew. The item is DROPPED, not deferred.

### What remains genuinely unverified

The buffer SIZING. `buf_16` on `rst_conv` versus `buf_4` elsewhere was
chosen by inspecting fanout, and that is still true. See "Sizing evidence"
below.

### One thing that is still open, and is real

`RSZ_DONT_TOUCH_LIST` was null in `pnr/openlane/config.json` and in all 28
runs on disk until 2026-09-06, so these buffers were unprotected in every
run. `canonical_v6_rszcorners` shows 10 of 12 hand-instantiated buffers
resized, including `u_rstbuf_conv` buf_16 -> buf_8 -- the one this document
sizes up deliberately. The key is now populated; no run has yet been made
with it set.

## Sizing evidence

### The buffer is not the cell this document claims

`u_rstbuf_conv` is `buf_16` in the synthesis netlist and **`buf_12`** by the
time STA reports it.
    06-yosys-synthesis/mnist_cnn_top.nl.v      sky130_fd_sc_hd__buf_16
    44-openroad-stamidpnr-3/max.rpt            sky130_fd_sc_hd__buf_12

The resizer downsized it. `RSZ_DONT_TOUCH_LIST` was null in this run and in
all 28 runs on disk until 2026-09-06. `canonical_v6_rszcorners` shows the
same instance at `buf_8`. **The deliberate buf_16 choice has never survived
to STA in any run on disk.** The table above describes the RTL, not silicon.

### Load per domain, measured

Reference counts in the synthesis netlist, minus the wire declaration and
the buffer's own driver:

    rst_conv       121 loads    buf_16 in RTL -> buf_12 at STA
    rst_fsm         97          buf_4
    rst_maxpool     53          buf_4
    rst_axi         29          buf_4
    rst_fc          24          buf_4
    rst_pooltot      3          buf_4
    rst_bload        1          buf_4

`rst_conv` is the heaviest, which supports the stated rationale.

The rest does not. `rst_fsm` carries 97 loads -- 80% of `rst_conv` -- on a
cell 4x weaker. `rst_bload` carries **1** load on the same `buf_4` as
`rst_fsm`'s 97. The load spread is 121x; the drive spread is 4x on a single
cell and 1x across the other six. The sizing does not track the load.

### Fanout at the buffer output is 11, not 121

STA reports fanout **11** at `u_rstbuf_conv/X`. Repair buffers sit between:
the first netlist consumer is `fanout1820/A (clkbuf_4)` driving 17 loads,
then `fanout1819` driving 17 more. `repair_design` rebuilt the distribution
tree beneath every manual buffer. The 121 figure is the RTL-level domain
size, not what any one cell drives.

### Transition time

`u_rstbuf_conv/X` slew: **0.059227 ns** against `set_max_transition 0.75`
-- 7.9% of the limit. Large unused margin, but at fanout 11 after repair
insertion that is expected and does not isolate the original choice.

### Domain representation in the top 1,000 setup paths (`max.rpt`)

    rst_conv       364 references
    rst_fsm        159
    rst_axi          0
    rst_bload        0
    rst_fc           0
    rst_maxpool      0
    rst_pooltot      0

Two of seven domains appear. The other five are entirely off the reported
critical set -- consistent with their load counts of 53, 29, 24, 3 and 1.

**This does not establish whether `buf_16` on `rst_conv` is correctly sized
or oversized.** +23.325 ns of slack on a 30 ns period is consistent with
both:
  - the buffer is oversized, and a smaller cell would still meet timing; or
  - the domain is simply wide and slow, and the slack comes from the paths
    being short, not from the buffer being strong.

What would separate them, none of which has been done:
  1. The load `rst_conv` actually drives -- fanout count and total pin
     capacitance at `u_rstbuf_conv/X` -- against the drive strength of
     `buf_16` versus `buf_4`. Available from the netlist plus Liberty; no
     run needed.
  2. The transition time at `u_rstbuf_conv/X` in `max.rpt`, against
     `set_max_transition 0.75`. If it is far below the limit the buffer has
     margin it is not using.
  3. A single run with `u_rstbuf_conv` at `buf_4`, everything else held,
     comparing worst slack on the `rst_conv` paths. That is the only test
     that measures the sizing decision itself.

Until one of those is done, the sizing remains a reasoned choice, not a
verified one -- which is what the original "honest limitation" was reaching
for, even though its stated mechanism was wrong.
Until then this is a *reasoned* structure, not a *verified* one.

## Source

`rtl/top/mnist_cnn_top.v`, lines 37–63 (the `RESET FANOUT BUFFER TREE`
block with the `STEP 7 DECISION` comment).
