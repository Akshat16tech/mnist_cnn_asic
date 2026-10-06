# Floorplan trial with flipped SRAMs (p4trial_r2), 2026-10-06

Verdict: PASS. Kill rule: din distinct-net length down at least 20 % and no negative worst slack at any of 9 corners; both met. The signoff checks of the trial ran on a Magic 8.3.489 stream-out (see the Magic section) and are clean.

What changed against the signed-off floorplan (so_ef854d9_eco2): the 11 SRAM locations and orientations (6 of 11 now S, FS or FN; config_p4trial.json, MACROS) and all 88 IO pins on the west edge (pin_order_p4trial.cfg). The macro move and the IO move ran together in one run; their split is estimated by the placement model only (model/), not measured. prediction.txt was written before the launch.

Not claimed: that the result carries over to the next RTL revision. That stays unverified until the list of SRAM ports whose drivers change is known.

## Numbers

- din distinct-net length 49569 -> 33093 um (33.2 % reduction; kill threshold 20 %; model prediction 49.2 %)
- all macro signal nets -26.6 %; IO nets +338 um with all 88 ports on the west edge
- worst slack at 9 corners after routing: setup 2.263 ns (max_ss 2.263 ns; signoff 1.446 ns), hold 0.126 ns; no corner negative
- signoff checks on the Magic 8.3.489 GDS: XOR count 0, layers none, KLayout DRC klayout DRC 0 (baseline so_ef854d9: klayout__drc_error__count=0), LVS clean (design__lvs_device_difference__count=0 design__lvs_error__co)
- antenna after routing 33 nets (pre-ECO baseline so_ef854d9 at the same step: 41); SRAM address pins above 0.077 ns at max_ss 219 of 220, worst 0.43 ns (signoff 216 of 220, worst 0.34 ns)

## Magic stream-out (two findings)

- Magic 8.3.621 (the build on PATH for every earlier run, including signoff) doubles the SRAM FIXED_BBOX that OpenLane 2.3.10 sets in scripts/magic/common/read.tcl (182120 x 178584 internal units instead of 91060 x 89292). Flipped or rotated SRAMs are then placed one macro height or width off in the Magic GDS (magic_8.3.621/sram_trans.log: 5 of 11 at the config placement, all N; KLayout GDS 11 of 11). The first stream-out of this run had 15,035,709 XOR differences.
- OpenLane 2.3.10 is built against Magic 8.3.489 (rev 0c36365). With 8.3.489 built from that revision (~/tools/magic-8.3.489): die boundary readback 0 0 440000 440000 (2,200 um), Magic GDS SRAM placement 11 of 11, trial XOR 0.
- The signed-off database re-streamed with 8.3.489 XORs to 0 against both signed-off GDS files on every compared layer; its 235/4 boundary is 2,200 um where the signed-off Magic GDS has 4,400 um (D-050). 235/4 is in the XOR ignore list, so that difference is shown by chain/chain.log (235/4 lines), not by the XOR count.

## Run 1

p4trial_r1 failed in the custom IO placement step: ioplace_parser 0.4.0 ships an ANTLR 4.10.1 parser but declares antlr4-python3-runtime below 4.10; the installed 4.9 runtime cannot load it. Run 2 used runtime 4.13.2 from a private PYTHONPATH (run1_ioplace/).

## Chain summary (chain/summary.txt)

```
p4trial_r2 closing chain summary
Magic path                         magic-8.3.489
D-050 repro (2,200 um boundary)    ok
din distinct-net length            49569 -> 33093 um, 33.2 % reduction (needs >= 20 %)
all macro nets                     -26.6 %; IO nets +338 um; routing DRC 0
SRAM addr slew max_ss (trial)      pins 220, above 0.077 ns 219, worst 0.4300 ns
trial antenna (step 56 metrics)    nets 33, pins 42; pre-ECO baseline so_ef854d9 step 56: nets 41, pins 50; max-slew count 229 (baseline step 56: 230)
baseline so_ef854d9 step 56 WNS    max_ff:11.436/0.0954 max_ss:1.6714/0.4982 max_tt:10.083/0.1612 min_ff:11.562/0.1230 min_ss:2.6562/0.6278 min_tt:10.218/0.2442 nom_ff:11.504/0.1279 nom_ss:2.1665/0.5675 nom_tt:10.155/0.2069
  WNS max_ff_n40C_1v95             setup 11.550480010489387  hold 0.13848578231701109
  WNS max_ss_100C_1v60             setup 2.2634694759158758  hold 0.7698839561555152
  WNS max_tt_025C_1v80             setup 10.32351122696412  hold 0.24816416291013443
  WNS min_ff_n40C_1v95             setup 11.707630751801975  hold 0.12612766743579218
  WNS min_ss_100C_1v60             setup 3.1804444422733416  hold 0.9071130769954122
  WNS min_tt_025C_1v80             setup 10.47710747814054  hold 0.34990877852260177
  WNS nom_ff_n40C_1v95             setup 11.630575942643212  hold 0.13364887352882954
  WNS nom_ss_100C_1v60             setup 2.7558613948687043  hold 0.8302907485445808
  WNS nom_tt_025C_1v80             setup 10.405387068721364  hold 0.29260728002123637
trial XOR (Magic vs KLayout)       0 (layers none)
trial KLayout DRC                  0
trial LVS                          design__lvs_device_difference__count=0 design__lvs_error__count=0 design__lvs_net_difference__count=0 design__lvs_property_fail__count=0 design__lvs_unmatched_device__count=0 design__lvs_unmatched_net__count=0 design__lvs_unmatched_pin__count=0
signoff re-stream XOR vs final/gds 0 (layers none)
signoff re-stream XOR vs klayout   0 (layers none)
kill rule (din >= 20 %, WNS >= 0 x9) PASS
TRIAL VERDICT                      PASS
stage status:
  0.stop         ok       session 45417 empty, no tool processes
  0.score        ok       din 49569 -> 33093 um (33.2 % reduction), neg corners none, corners 9
  1.magic        ok       already built at /home/ak_4682/tools/magic-8.3.489 (Step 1184)
  2.repro        ok       readback 0 0 440000 440000, GDS 235/4 (0,0;2200,2200)
  3.stream       ok       /home/ak_4682/scratch/p4_trial_4p2/chain/t_stream/mnist_cnn_top.magic.gds
  3.xor          ok       count 0, layers none
  3.drc          ok       klayout DRC 0 (baseline so_ef854d9: klayout__drc_error__count=0)
  3.spice        ok       design__core__area=4567190 design__core__bbox=30.36 32.64 2169.36 2167.84 design__critical_disconnected_pin__count=0 des
  3.lvs          ok       design__lvs_device_difference__count=0 design__lvs_error__count=0 design__lvs_net_difference__count=0 design__lvs_proper
  4.stream       ok       /home/ak_4682/scratch/p4_trial_4p2/chain/s_stream/mnist_cnn_top.magic.gds
  4.xor_old      ok       vs signed-off final/gds: count 0, layers none
  4.xor_kl       ok       vs signed-off final/klayout_gds: count 0, layers none
```

## Comparison (compare/compare.txt)

```
1. macro signal nets, distinct nets, routed um (HPWL where a net has no wire): baseline so_ef854d9_eco2 (docs/evidence/macro_baseline_2026-10-06) vs p4trial_r2
   class    b_nets       b_um t_nets       t_um    delta
   din          61      49569     40      33093  -33.2 %
   dout         88       5103     88       2339  -54.2 %
   addr        220      11357    220      12036   +6.0 %
   clk          13      11997      9       9458  -21.2 %
   csb/web      22      10473     22       7944  -24.2 %
   wmask        11        278     11        278   +0.1 %
   total       415      88777    390      65148   -26.6 %
   trial nets without a routed wire: 0 (baseline 0)
2. IO nets (nets on top-level ports): baseline 88 nets 4792 um routed (0 unrouted), sides {'S': 22, 'W': 22, 'N': 22, 'E': 22}; trial 88 nets 5130 um (0 unrouted), sides {'W': 88}; delta +338 um
3. worst slack per corner (ns), base signoff final/metrics.json vs trial 56-openroad-stapostpnr metrics: corner, setup base/trial, hold base/trial
   max_ff_n40C_1v95       setup 11.408703638056625 / 11.550480010489387   hold 0.0893493082588716 / 0.13848578231701109
   max_ss_100C_1v60       setup 1.4464589935228476 / 2.2634694759158758   hold 0.48908523060276565 / 0.7698839561555152
   max_tt_025C_1v80       setup 10.053448136318515 / 10.32351122696412   hold 0.15359070006113998 / 0.24816416291013443
   min_ff_n40C_1v95       setup 11.547890082144294 / 11.707630751801975   hold 0.12039036774917486 / 0.12612766743579218
   min_ss_100C_1v60       setup 2.486515952406514 / 3.1804444422733416   hold 0.6241796145505389 / 0.9071130769954122
   min_tt_025C_1v80       setup 10.203401079514286 / 10.47710747814054   hold 0.24114111390233522 / 0.34990877852260177
   nom_ff_n40C_1v95       setup 11.485243303717393 / 11.630575942643212   hold 0.1254272277097464 / 0.13364887352882954
   nom_ss_100C_1v60       setup 1.9824995539678874 / 2.7558613948687043   hold 0.5650180483411102 / 0.8302907485445808
   nom_tt_025C_1v80       setup 10.134274151153983 / 10.405387068721364   hold 0.20423885383236232 / 0.29260728002123637
   corners 9; negative in trial: none
4. whole-design worst setup at max_ss (standalone STA, trial): 2.263469 ns, _41420_/Q -> _42816_/D (baseline signoff +1.446459; trial - baseline +0.8170 ns)
   trial worst hold at min_ff (standalone): 0.126128 ns (baseline Pack B min_ff 0.120390); SRAM paths: setup from SRAM min 6.868239, setup into SRAM min 18.417145, hold from SRAM min 15.014565, hold into SRAM min 0.192350
5. max-slew at max_ss (same read lines, vendor TT SRAM lib, limit 0.04 ns): baseline listed 220 (count 220), SRAM addr pins 220, above 0.077 ns 216, worst 0.3400 ns, srams 11
   trial: listed 228 (count 228), SRAM addr pins 220, above 0.077 ns 219, worst 0.4300 ns, srams 11
6. metrics (base = signoff final / trial = 56-openroad-stapostpnr state; trial DRC and LVS PENDING, Magic GDS invalid until the 8.3.489 re-stream):
   antenna__violating__nets = 0 / 33
   antenna__violating__pins = 0 / 42
   design__instance__count = 58624 / 58225
   design__max_cap_violation__count = 0 / 0
   design__max_slew_violation__count = 220 / 229
   power__total = 0.022813208401203156 / 0.02288956753909588
   route__drc_errors = 0 / 0
   route__wirelength = 1391870 / 1387272
   timing__hold__tns = 0 / 0
   timing__setup__tns = 0 / 0
7. runtime and peak RSS: run stopped at step 64 by decision; time file: not written
8. KILL RULE (din and WNS parts): din reduction 33.2 % (needs >= 20 %; model predicted 49.2 %), negative WNS corners: none, corners checked 9 -> din/WNS PASS; verdict PARTIAL: DRC and LVS pending (Magic 8.3.489 re-stream)
```

Note on compare.txt section 6: the baseline column there is the post-ECO signoff metrics file; the antenna and slew rows of chain/summary.txt use the pre-ECO baseline at the same flow step instead.

Files: config_p4trial.json, pin_order_p4trial.cfg, prediction.txt, model/ (placement model inputs and outputs), compare/ (STA scripts and logs, per-class table, score.json), chain/ (closing chain script, log, per-stage logs and state), magic_8.3.621/ (the first stream-out log and the GDS placement check), run1_ioplace/ (run 1 parser failure). MANIFEST.sha256 covers every file.
