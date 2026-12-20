cd ~/review_tmp/derate_decomp_2026-12-18
S=$PWD/sdc_copy.sdc
SDC=$S RC=max STDLIB=ss_100C_1v60 SRAMLIB=sky130_sram_1kbyte_1rw1r_8x1024_8_SS_1p6V_100C_EST.lib TAG=max_ss openroad -exit -no_splash decomp.tcl > max_ss.log 2>&1; echo max_ss rc=$?
SDC=$S RC=max STDLIB=ff_n40C_1v95 SRAMLIB=sky130_sram_1kbyte_1rw1r_8x1024_8_FF_1p95V_n40C_EST.lib TAG=max_ff openroad -exit -no_splash decomp.tcl > max_ff.log 2>&1; echo max_ff rc=$?
