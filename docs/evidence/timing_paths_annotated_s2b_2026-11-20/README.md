# Worst setup and worst hold paths of s2b, taken apart

setup_path_max_ss.txt and hold_path_max_ff.txt are the two paths as OpenSTA reports them (from clock_tree_s2b_2026-11-17/run/clk_max_ss.log and period_sweep_s2b_2026-11-19/down/p14.5_max_ff_n40C_1v95.log; hold does not depend on the period). The sums below rebuild each slack from the report lines.

## Setup, _29279_ to _29726_, max_ss, slack +0.7534 ns

| Part | ns |
|---|---|
| Launch clock latency to _29279_/CLK | 3.2961 |
| Clock to Q | 1.0220 |
| Data path, 24 logic stages plus buffers | 12.7467 |
| Arrival | 17.0648 |
| Period | 15.5000 |
| Capture clock latency to _29726_/CLK | 2.9747 |
| Clock uncertainty | -0.5000 |
| Clock reconvergence pessimism removal | +0.1092 |
| Library setup time | -0.2657 |
| Required | 17.8181 |

The capture clock arrives 0.3214 ns earlier than the launch clock, so skew costs this path 0.3214 ns. Of the 12.7467 ns data path, 4.4039 ns (34.5 %) is buffering: a five-deep fanout tree on _29279_/Q (fanout2938 to fanout2934, 2.5105 ns), three max-cap buffers (1.0899 ns) and wire57 with fanout1054 (0.8035 ns). The 24 logic stages take 8.3428 ns.

## Hold, _29361_ to _29364_, max_ff, slack +0.0643 ns

| Part | ns |
|---|---|
| Launch clock latency to _29361_/CLK | 1.1769 |
| Clock to Q | 0.2409 |
| Two gates and the wire to D | 0.2596 |
| Arrival | 1.6774 |
| Capture clock latency to _29364_/CLK | 1.4106 |
| Clock uncertainty | +0.2500 |
| Clock reconvergence pessimism removal | -0.0318 |
| Library hold time | -0.0158 |
| Required | 1.6130 |

The capture clock arrives 0.2337 ns later than the launch clock, which works against hold. Without the 0.25 ns hold uncertainty the slack would be 0.3144 ns.
