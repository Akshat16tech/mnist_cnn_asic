# Clock root input net and hold-fix cells at max_ff, p63_19ns_eco, 2026-10-14

Read-only OpenSTA with the corner setups of docs/evidence/input_hold_cells_19ns_2026-10-14 (max_ss, min_ff) and docs/evidence/signoff_audit_2026-10-13/sta_tcl (max_ff). Every number is in summary.txt.

- C3, input side of the clock root: the clk port net, from the port to clkbuf_0_clk/A, is routed without a buffer. Its slew at pin A and its wire delay are in summary.txt with the SDC set_max_transition. The arrival at the port reads NA in OpenSTA; the SDC sets no clock source latency, so the arrival at pin A is the port-net wire delay. The output side of clkbuf_0_clk (step 1688) is included.
- Clock pin position: pnr/openlane/pin_order_p4trial.cfg has one section, #W, with the single pattern .*, so every IO, clk included, is placed on the west edge and clk has no position of its own (pin_origin.txt).
- Hold-fix cells at max_ff: the minimum, 0.0555 ns, equals the max_ff hold slack in metrics.json (0.0555 ns), which checks the trace. At the tighter of max_ff and min_ff the median is 0.4242 ns; 42 cells (1.3 %) sit within 0.1 ns above the 0.2 ns post-route repair margin and 616 sit above 0.5 ns. Likely mechanism, not measured: the cells inserted after CTS were sized against wire delay estimated from placement, and routed wire adds delay on short paths. Whether any cell could be removed was not tested.

Limits: the other 7 corners are not traced; SRAM timing uses the estimate libraries at max_ss, min_ff and max_ff; 238 drivers are unannotated, as in the signoff STA.
