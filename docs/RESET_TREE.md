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

**The skew this was intended to control was never constrained or measured.**
There is no `set_max_delay` on the reset paths, so STA does not bound
reset-removal skew, and the buffer sizing (`buf_16` vs `buf_4`) was chosen
by inspection of fanout, not by a timing target.

Recommended next step: constrain the reset tree explicitly with
`set_max_delay` from `rst_sync/Q` to each `u_rstbuf_*/A`, re-run, and
confirm the buffer sizing against a target rather than against intuition.
Until then this is a *reasoned* structure, not a *verified* one.

## Source

`rtl/top/mnist_cnn_top.v`, lines 37–63 (the `RESET FANOUT BUFFER TREE`
block with the `STEP 7 DECISION` comment).
