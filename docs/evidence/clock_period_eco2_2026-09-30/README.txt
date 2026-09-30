Minimum clock period of so_ef854d9_eco2 at the nine PDK corners (2026-09-30)

Setup: standalone OpenSTA (OpenROAD ad808fd) on final/odb with the min, nom or max SPEF, the sky130_fd_sc_hd ss_100C_1v60, tt_025C_1v80 or ff_n40C_1v95 Liberty plus the SRAM TT Liberty, syn/constraints.sdc and propagated clocks; one script per corner (*.tcl, logs *.log.txt), run by run_all.sh, table by min_period.py.

Method: the worst setup slack is split by launch and capture edge. A same-edge path meets down to T minus its slack; the SRAM read port launches on the falling edge, so an SRAM-to-register path gets half a cycle and meets down to T minus twice its slack. The minimum period is the larger of the two. report_clock_min_period (same-edge register paths, OpenSTA MinPeriodEndVisitor) agrees with 30 ns minus the worst rise-to-rise slack within 0.007 ns at all nine corners. Port paths use the SDC's fixed IO delays.

corner              ws_all      rr      ff      fr      rf      in     out |    T-ws   M_reg  H_half    P_io    M_io | minT_rg minT_io | check
min_ss_100C_1v60     2.487   2.487   none    6.661   none   14.930  17.950 |  27.513  27.510  16.678  15.070  27.510 |  27.510  27.510 | ok
   worst path: _42633_/Q -> _42816_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
min_tt_025C_1v80    10.203  15.547   none   10.203   none   19.430  20.350 |  19.797  14.450   9.593  10.570  14.450 |  14.450  14.450 | ok
   worst path: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
min_ff_n40C_1v95    11.548  20.813   none   11.548   none   20.813  21.349 |  18.452   9.180   6.904   9.187   9.190 |   9.180   9.187 | ok
   worst path: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
nom_ss_100C_1v60     1.982   1.982   none    6.567   none   14.942  17.710 |  28.017  28.020  16.867  15.058  28.020 |  28.020  28.020 | ok
   worst path: _42633_/Q -> _42816_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
nom_tt_025C_1v80    10.134  15.238   none   10.134   none   19.411  20.198 |  19.866  14.760   9.731  10.589  14.760 |  14.760  14.760 | ok
   worst path: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
nom_ff_n40C_1v95    11.485  20.629   none   11.485   none   20.804  21.242 |  18.515   9.370   7.030   9.196   9.370 |   9.370   9.370 | ok
   worst path: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
max_ss_100C_1v60     1.446   1.446   none    6.473   none   14.970  17.469 |  28.554  28.550  17.055  15.030  28.550 |  28.550  28.550 | ok
   worst path: _42633_/Q -> _42816_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
max_tt_025C_1v80    10.053  14.923   none   10.053   none   19.409  20.040 |  19.947  15.080   9.893  10.591  15.080 |  15.080  15.080 | ok
   worst path: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D
max_ff_n40C_1v95    11.409  20.425   none   11.409   none   20.806  21.124 |  18.591   9.580   7.183   9.194   9.580 |   9.580   9.580 | ok
   worst path: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D; worst half-cycle: u_feat_buf.g_sram[3].u_sram/dout1[4] -> _41441_/D

slack columns (ns): worst setup slack overall, by launch/capture edge (rr rise-rise, ff fall-fall, fr fall-rise, rf rise-fall) and for paths from inputs / to outputs.
T-ws: the method in packB/clock_period.txt. M_reg, M_io: report_clock_min_period without and with -include_port_paths (same-edge paths only).
H_half = T - 2 x worst half-cycle slack (a half-cycle path gains T/2, so its slack moves 0.5 ns per ns of period). P_io = T - worst port-path slack (fixed IO delays).
minT_rg = max(M_reg, H_half): smallest period with every register and macro path met. minT_io adds P_io with the SDC IO delays held fixed.
check: ws_all equals the worst of the four edge classes.

Limiting path at max_ss (paths_max_ss.log.txt, endpoint_734.log.txt): _42633_ (u_conv.chan_cnt[2]) to _42816_ (conv_img_rd_addr_w[10]), 66 cells, 27.698 ns from clock pin to D, slack 1.446 ns; from rtl/conv/conv_engine.v line 330. Worst half-cycle path: u_feat_buf.g_sram[3] dout1[4] to _41441_ (u_feat_buf.raw_data[4]), slack 6.473 ns, of which 4.897 ns is 20 wire buffers between the macro and the bank mux _20439_.

Correction: docs/evidence/signoff_checks_eco2_2026-09-30/packB/clock_period.txt states that period minus worst setup slack is the smallest period. That holds at ss, where the worst path is same-edge. At tt and ff the worst-slack path is the half-cycle SRAM read, so its 'period - ws' column overstates the minimum by 4.87 to 5.35 ns at tt and 9.01 to 9.27 ns at ff. Its report_clock_min_period column is correct at all nine corners and equals minT_rg here.

Limits: the SRAM Liberty is TT only, so every corner times the macro with TT data (LIM-01). Setup only; hold is covered by the signoff STA table.

Files: README.txt, min_period_table.txt, min_period.py, run_all.sh, 9 corner scripts and logs, paths_max_ss.tcl and .log.txt, endpoint_734.tcl and .log.txt.
