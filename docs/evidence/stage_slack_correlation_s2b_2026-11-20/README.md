# Slack per flow stage and path-group slack bars on s2b

stage_table.py reads the worst setup and hold path from each STA step's own max.rpt and min.rpt: the four mid-PnR STA steps of p119_final_t1550 (single corner, tt_025C_1v80, estimated parasitics), the post-route STA of that run at nom_tt_025C_1v80, and the s2b signoff STA at the same corner. Run from the repo root: python3 stage_table.py.

The per-corner timing metrics in each step's state_out.json are not used: the mid-PnR STA steps update only the corner-free keys, so the per-corner keys carry the pre-PnR values (worst -22.6414 ns at nom_ss, _29162_ to _29804_, the unbuffered synthesis netlist) forward until post-route STA.

## Slack per stage at the tt corner (stage_table.txt)

| stage (step) | setup WS (ns) | vs signoff | hold WS (ns) | vs signoff | setup limiter |
|---|---|---|---|---|---|
| global placement, before repair (30) | -66.8158 | | -1.8653 | | _29162_ to _30240_ |
| after CTS (35) | +4.3063 | +0.6589 | -0.6925 | -0.9718 | u_feat_buf.g_sram[3].u_sram to _29783_ |
| after CTS resizer, hold repair (37) | +3.7731 | +0.1257 | +0.2651 | -0.0142 | s_araddr[1] to _31727_ |
| after GRT resizer (44) | +3.6435 | -0.0039 | +0.3293 | +0.0500 | s_araddr[1] to _31727_ |
| post-route, before ECO (56) | +3.6044 | -0.0430 | +0.2917 | +0.0124 | s_araddr[1] to _31727_ |
| s2b signoff (ECO) | +3.6474 | 0 | +0.2793 | 0 | s_araddr[1] to _31727_ |

From step 37 the setup limiter at this corner is one in2reg port path, and the global-route estimate (step 44) is within 0.0039 ns of signoff setup. At max_ss the signoff limiter is reg2reg _29279_ to _29726_ (+0.753 ns, path_groups_s2b_2026-11-18).

## Slack bars (slack_bars.png)

slack_bars.py draws slack_bars.png (sha256 first 16 6e54c0cacd864294) with the worst setup and hold slack per path group (reg2reg, reg2sram, sram2reg, in2reg, reg2out) at 9 corners from path_groups_s2b_2026-11-18/table.txt. Groups with no paths (in2sram, sram2out) are left out. Run: python3 slack_bars.py ../path_groups_s2b_2026-11-18/table.txt slack_bars.png

Redrawn 29 Dec 2026: the legend no longer names the two groups without paths, and it no longer covers a bar.
