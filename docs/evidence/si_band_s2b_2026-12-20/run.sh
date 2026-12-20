cd ~/review_tmp/si_band_2026-12-18
for f in 1.0 0.5 1.5; do STDLIB=ss_100C_1v60 SRAMLIB=sky130_sram_1kbyte_1rw1r_8x1024_8_SS_1p6V_100C_EST.lib CRF=$f TAG=max_ss openroad -exit -no_splash si.tcl > max_ss_f$f.log 2>&1; echo max_ss f$f rc=$?; done
for f in 1.0 0.5 1.5; do STDLIB=ff_n40C_1v95 SRAMLIB=sky130_sram_1kbyte_1rw1r_8x1024_8_FF_1p95V_n40C_EST.lib CRF=$f TAG=max_ff openroad -exit -no_splash si.tcl > max_ff_f$f.log 2>&1; echo max_ff f$f rc=$?; done
