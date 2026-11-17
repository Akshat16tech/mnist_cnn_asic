# Macro nets and slack on the signed-off 19 ns database (2026-10-09)

The "after" table for the floorplan loop. Same method as docs/evidence/macro_baseline_2026-10-06 (the "before", on
so_ef854d9_eco2: 30 ns, old RTL, old floorplan): its body.tcl and corner wrappers, with only the database paths changed
(max_ss_100C_1v60.tcl, min_ff_n40C_1v95.tcl; ss or ff cell Liberty, TT SRAM Liberty, max or min SPEF,
syn/constraints.sdc, which is the 19 ns SDC). Database: p63_19ns_eco (Phase 2 RTL, adopted floorplan, post-route ECO).

The baseline's log parser was not kept. parse_macro.py is new and was checked first: run on the committed baseline logs
it reproduces the committed per_macro.csv and macro_nets.csv byte for byte and the summary totals (parser_check/).
The first version failed that check (net names lost their escapes; totals summed unrounded values) and was fixed
before any new number was produced (parser_check/check_parser.sh, check_parser.out).

## Net length on the 11 macros' signal pins (groups_before_after.txt; distinct nets, routed length)

See groups_before_after.txt for every group. Distinct-net routed length 88,777 to 61,149 um (-31.1 %), HPWL 81,330 to
55,551 um (-31.7 %); din -35.5 %, addr -44.8 %, dout -53.0 %, clock -19.5 %; csb grew 31.0 % (5,312 to 6,961 um). Distinct
nets 415 to 393; nets on 2 or more macros 32 to 37 (up to 4 macros).

## Slack per macro (compare.txt; before at 30 ns, after at 19 ns)

The periods differ by 11 ns, so the slack columns are not like for like. At 19 ns: worst setup from an SRAM 3.468 ns
(u_feat_buf.g_sram[4], max_ss), into an SRAM 9.231 ns (u_weight_buf.g_sram[1]); worst hold from an SRAM 9.590 ns, into
an SRAM 0.112 ns (u_feat_buf.g_sram[2], min_ff; before 0.186 ns at 30 ns). Control: whole-design setup +2.934183 ns at
max_ss, the 6.1 signoff value; hold +0.111646 ns at min_ff with the TT SRAM Liberty (6.1 reports +0.0458 ns with the
SS/FF SRAM estimate libraries).

## Reading

- The adopted floorplan (D-063) cut the macro signal wiring by about a third; the largest cuts are on the
  SRAM data and address nets. csb is the one group that grew.
- The longest nets touching the macros are clock nets (clknet_5_7__leaf_clk 2,224 um, 3 macros), the same nets as the
  long-wire waiver W-LONGWIRE.
- Hold into the SRAMs is the smallest margin on the macros (0.112 ns, TT SRAM Liberty), the same live risk as LIM-01.
