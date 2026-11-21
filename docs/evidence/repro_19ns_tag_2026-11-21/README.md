# Clean rebuild of the 19 ns record from its tag (2026-11-21)

Question: does a fresh clone of tag signoff-19ns-2026-10-15 rebuild the 19 ns layout of record (p63) with the same signoff results?

Scope: this is the 19 ns layout that README.md and docs/REPRODUCE.md point to. The s2b layout at 15.5 ns is not rebuilt here.

Method: scripts/reproduce_19ns.sh flow, run under run_guarded: clone of the tag, tools recorded in deps.txt, full flow r19 with Magic pinned to 8.3.489, the post-route ECO from scripts/eco/strike2b, signoff from the ECO state, hybrid Magic DRC, 11 STA runs with the SRAM estimate libraries, then a compare against p63 (run.log, repro.log, compare.txt).

Result (run.log):
- Signoff checks, p63 to reproduction: KLayout DRC, LVS, XOR, route DRC, antenna nets, max cap and max fanout all 0 to 0. Hybrid Magic DRC 0.
- Flow STA: setup and hold worst slack at all 9 corners identical, delta +0.0000 ns on all 18.
- SRAM address pins above 0.077 ns: 0 of 220, worst 0.073899 ns.
- Estimate-library STA: 11 of 11 logs with RESULT lines, 0 lines differing from p63 (summary_diff.txt is empty).
- Numeric metrics: 291 in the reference, 2 differ, 0 missing. Gates failing: none. Verdict REVIEW.

The two differing metrics:
- design__lint_warning__count: 443 in p63, 0 here. 443 is the count lint_fix_2026-10-15 records before its change: 442 TIMESCALEMOD on OpenLane's generated stubs and 1 UNUSEDSIGNAL on rq_prod_r[22:0]. That change turned the timescale line of the 12 RTL files into a comment and waived the unused bits in place, with no line moved and the netlist unchanged. The clone has 0 timescale lines in those 12 files and the lint_off pair in rtl/control/fsm_controller.v, so 0 is the expected count. Accepted with this note.
- VSS average drop at nom_tt_025C_1v80: 1.45453e-06 to 1.45149e-06 V, 0.209 %, under the 1 % metric gate.

Waivers in rtl/control/fsm_controller.v behind the count of 0. The tag and the RTL of record carry the same four, each closed by a lint_on (line numbers of the RTL of record; the tag's are 11 higher after line 155):
- Lines 152 to 155, WIDTHEXPAND on c1_base and c2_base: inside `ifdef ADDR_SHADOW (lines 151 to 156), read only by the SHADOW MISMATCH check at line 251. The flow lint does not define ADDR_SHADOW.
- Lines 184 to 186, UNUSEDSIGNAL on scaled_full [63:0]: the requantize function that holds it is inside `ifdef ADDR_SHADOW (lines 177 to 199), and only scaled_full[31:0] is read (line 193).
- Line 219, UNUSEDSIGNAL on rq_prod_r [54:0]: [22:0] is never read, as lint_fix_2026-10-15 records; the reason is in the line's comment.
- Lines 283 to 292, UNUSEDSIGNAL on pool_base and pool_quad_off [15:0]: only [12:0] of each is read, in pool_read_addr (line 293).
Only the rq_prod_r waiver states its reason in the code; the other three reasons are read from the code here.
