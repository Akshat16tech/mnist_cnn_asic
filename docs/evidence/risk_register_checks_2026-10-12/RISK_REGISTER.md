# Risk register: every known violation, warning, thin margin and limitation

Drafted 2026-10-12 16:00 from the project records and the worst_path_reports.sh path reports; updated 16:30 with check_a1_a5_b3_b5_e8 and 16:45 with check_sram_tables_sta. Rule: nothing here is
deleted or softened. Each row is fixed, waived with a reason, or stated as a limitation in the README.
Rows marked CHECK still need a read-only step before they can be written up.

## A. Violations that still exist in the signed-off database (must be in the README, not hidden)

| ID | What | Number | Why it is accepted | What a reviewer will ask | Status |
|---|---|---|---|---|---|
| A1 | Every SRAM timing table is used far outside its characterized range | check_sram_tables_sta: all 40 SRAM tables in TT, SS EST and FF EST stop at 0.04 ns on every slew axis. Worst routed slews at max_ss: clk1 0.7402 (18.5x the last index), clk0 0.7344, din0 0.6567, csb1 0.5492, csb0/web0 0.5459, addr1 0.0739, addr0 0.0705; at min_ff clk1 still 0.3784. addr pins exceed the table only at max_ss | Constraint values do not move with slew in any sample (TT setup 0.1030 / hold -0.0560; SS EST 0.1988 / -0.1081; FF EST 0.0639 / -0.0347), so extrapolated = capped and the STA numbers carry no extrapolation error, but the model has no slew sensitivity at all: SRAM setup/hold at 0.3-0.74 ns clock edges are simply not characterized | "Your SRAM sees 0.74 ns clock edges; it was characterized up to 0.04 ns?" Yes; the README must say so in those words; W-SLEW (addr only) understates it | OPEN (1528): print the table values to prove flatness; clk->dout1 delay arcs take the clock slew (past by up to 0.70 ns) and set the setup-from-SRAM and half-cycle numbers |
| A7 | Thinnest slew margin in the design: SRAM clock pin | check_sram_slew: OpenSTA applies the 0.75 ns signoff limit (not the Liberty default 0.5) to SRAM clk pins; u_feat_buf.g_sram[7].u_sram/clk1 0.7402 ns at max_ss = slack 0.0098 ns (1.3 % of the limit), on the 2,163.50 um leaf clknet_5_31__leaf_clk; CTS_MAX_SLEW 0.5 was the CTS target | passes; the leaf wire length sets it; CTS is nondeterministic run to run (E1), so a rebuild could cross 0.75 | "How close is your worst slew to the limit, and is it stable?" | user decision 16:47: accept and document; add "0 non-addr max_slew violators" to the 6.3 gates and check repro19's SRAM clock slews with the same script; if repro19 crosses 0.75 the decision reopens. check_sram_slew_rebuild: repro19 worst SRAM clock pin is the same pin on the same leaf (2,163.50 um, 4 clk1 pins): 0.7401 ns, slack 0.0099 at max_ss; worst move across 9 corners +0.0102 ns (clk0, max_ff); csb1 moved most, +0.0588 (0.6079, slack 0.1421); 0 non-addr SRAM slew violators and 0 addr pins above 0.077 at every corner. Gate passed; decision stands |
| A2 | 32 constant outputs without ANTENNADIFFAREA | s_rdata[31:4], s_rresp, s_bresp | tie outputs, no gate is driven inside the block | "who protects these pins at the chip level?" | waived W-TIEANT |
| A3 | Lint | 443 = 442 TIMESCALEMOD + 1 UNUSEDSIGNAL rq_prod_r[22:0] | low bits dropped by >> 23 by design | none if explained | waived W-LINT |
| A4 | Long wires | 27 nets > 1,000 um (5 clock, 6 SRAM address, 16 other); longest clknet_5_7__leaf_clk 2,224.49 um | ERROR_ON_LONG_WIRE off by design; all timing met | "why a 2.2 mm clock leaf?" (see B3) | waived W-LONGWIRE |
| A5 | Metrics stale after the ECO | metric route__wirelength 1,178,394 um = pre-ECO; real post-ECO 1,211,759 um over 24,025 nets (+33,365 um, +2.83 %, +98 nets); method reproduces the metric exactly on the pre-ECO DEF | OpenLane metrics not recomputed after the external ECO | "which wirelength is real?" 1,211,759 um (DEF sum, p63 final) | CLOSED (check_a1_a5_b3_b5_e8); quote the DEF value with its source |
| A6 | Unannotated drivers | 238 = 106 CTS dummy-load outputs + 44 tie cells + 88 SRAM dout0 (port 0 write-only) | none drives a net; 0 partially annotated | none if listed | item 4 evidence (pending commit) |

## B. Thin or notable margins (true, positive, but must be explained)

| ID | What | Number (corner) | Explanation | Status |
|---|---|---|---|---|
| B1 | Worst hold | +0.0555 ns, max_ff (flow); +0.0458 with SS/FF SRAM estimate libs; rebuild +0.0468 | the slack already subtracts a 0.25 ns hold uncertainty, so 0.3055 ns before the guard band; capture clock 0.3637 ns later than launch; one hold buffer (hold230, dlygate4sd3_1, 0.3510 ns) holds it, without it the path is -0.2955 | write up (item 5) |
| B2 | Worst setup path anatomy | +2.934 ns, max_ss; 13.875 ns of logic after Q | 8 fanout-buffer stages = 3.527 ns and 4 long-wire buffers = 1.656 ns, together 37.4 % of the logic; one or4bb_1 = 1.200 ns; clock skew -0.5261 ns (capture earlier); CRPR credit +0.1376 | write up; the fanout chain from _28760_ is the "what I would change" item (register duplication) |
| B3 | Clock wire on the hold path | launch _29020_ is on clknet_5_7__leaf_clk (driver clkbuf_5_7__f_clk, 8 sinks, 0.3015 pF), the longest net post-ECO: 2,225.24 um DEF sum (2,224.49 um in wire_lengths.csv; different measure, quote one with its source); capture side has a 0.1233 ns wire delay (slew 0.1599 -> 0.2932) | long leaf wires create the skew that hold has to cover | CLOSED (check_a1_a5_b3_b5_e8) |
| B4 | Hold into the SRAMs | 0.112 ns min_ff (TT SRAM lib) | SRAM hold is a scaled estimate at FF (B5) | LIM-01 |
| B5 | EM on via4 | 23.74 % of the limit, one cut per via | CLOSED (check_sram_tables_sta): all four PDN via4 definitions are VIARULE M4M5_PR, CUTSIZE 800, no ROWCOL = 1 cut; 3,210 cuts; enclosure arithmetic matches the via names | none |

## C. Models and estimates (the numbers depend on assumptions)

| ID | What | Effect | Status |
|---|---|---|---|
| C1 | SRAM timing at SS/FF is the vendor TT Liberty scaled x1.93 / x0.62 (D-059); SPICE characterization was not affordable (D-058) | SRAM-path slacks at SS/FF are estimates | limitation LIM-01 |
| C2 | Flat 5 % OCV derate (early 0.95 / late 1.05), no POCV/AOCV | pessimism unknown in size | limitation |
| C3 | Clock uncertainty 0.5 ns setup (2.63 % of 19 ns), 0.25 ns hold; no jitter source behind the numbers | conservative guard band, not derived | state it |
| C4 | I/O delays fixed 6.0 ns in and out (31.6 % of the period), not from a host spec | the input limiter s_awvalid depends on it | limitation |
| C5 | Power: one image, nom_tt, SRAM power from the TT library | 33.20 mW / 217.2 uJ are one-image numbers | state it |
| C6 | Clock source latency 0, clock transition 0.15 ns at the port | block-level assumption | state it |
| C7 | Golden-model accuracy compares digits only, not logits | a corrupted losing logit is invisible | limitation |

## D. Not analysed (say so plainly)

SI / crosstalk; dynamic IR and decap; second STA engine; foundry DRC deck (open decks only);
DFT (scan, ATPG, MBIST); synchronizer MTBF on AXI inputs; reset mid-inference and back-to-back
images; 10,000-image RTL run (about 210 h); pad ring, ESD, seal ring, shuttle precheck; silicon.

## E. Process and reproducibility

| ID | What | Status |
|---|---|---|
| E1 | Rebuild not bit-identical: steps 01-33 identical, first difference in CTS (step 34); cause untested | 6.3 evidence; limitation |
| E2 | Stale weights file tb/test_top/weights_all.hex (ce33e5b2) caused one bad CVC run | item 3 (git mv to stale/) |
| E3 | 9 local commits not pushed (origin was 14b88bb) | item 12 |
| E4 | No CI | item 9 |
| E5 | Magic error.log 72 lines = OpenRAM bitcell boundary layer | classed in 6.6 |
| E6 | No written spec before the design | 01 says so; do not back-date |
| E7 | Script delivery: 1519 ran without the sha gate | rule re-stated; every later run gated |
| E8 | LIM-20 (DECISIONS.md:877; WAIVERS.md:43). Both lines are live in both SDCs: line 11 set_clock_transition 0.15 (ideal clocks, pre-CTS) and line 45 set_input_transition 0.15 on the clk port (propagated, signoff). SDC_RATIONALE.md:13 names line 45 only | CLOSED (check_sram_tables_sta): doc incomplete, not stale; add line 11 to the rationale row in the docs commit |

## F. How to use this file

- README limitations section = sections A, C and D in one paragraph each.
- Every CHECK row becomes one read-only step before the README is written.
- Review: rows B1, B2 and A1 are the three questions a reviewer is most likely to raise; each answer above
  uses numbers from the report.
