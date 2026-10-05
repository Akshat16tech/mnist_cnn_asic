* sky130_sram_1kbyte_1rw1r_8x1024_8: clk0 fall -> dout0, TT 1.8 V 25 C, 0.0069 pF loads [cost probe r50_06: .tran 50p 6n, no .meas]
.lib "/home/ak_4682/.volare/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.tech/ngspice/sky130.lib.spice" tt
.include "/home/ak_4682/scratch/sram_trim/trim.spice"
.temp 25
X1 din0_7 din0_6 din0_5 din0_4 din0_3 din0_2 din0_1 din0_0 addr0_9 addr0_8 addr0_7 addr0_6 addr0_5 addr0_4 addr0_3 addr0_2 addr0_1 addr0_0 addr1_9 addr1_8 addr1_7 addr1_6 addr1_5 addr1_4 addr1_3 addr1_2 addr1_1 addr1_0 csb0 csb1 web0 clk0 clk1 wmask0_0 dout0_7 dout0_6 dout0_5 dout0_4 dout0_3 dout0_2 dout0_1 dout0_0 dout1_7 dout1_6 dout1_5 dout1_4 dout1_3 dout1_2 dout1_1 dout1_0 vccd1 vssd1 sky130_sram_1kbyte_1rw1r_8x1024_8
Vclk0 clk0 0 PWL(0n 0 5n 0 5.005n 1.8 10n 1.8 10.005n 0 15n 0 15.005n 1.8 20n 1.8 20.005n 0 25n 0 25.005n 1.8 30n 1.8 30.005n 0 35n 0 35.005n 1.8 40n 1.8 40.005n 0)
Vclk1 clk1 0 0
Vcsb1 csb1 0 1.8
Vcsb0 csb0 0 PWL(0n 0 13n 0 13.005n 0 23n 0 23.005n 0 33n 0 33.005n 0)
Vweb0 web0 0 1.8
Vwmask0_0 wmask0_0 0 1.8
Vaddr0_0 addr0_0 0 0
Vaddr0_1 addr0_1 0 0
Vaddr0_2 addr0_2 0 0
Vaddr0_3 addr0_3 0 0
Vaddr0_4 addr0_4 0 0
Vaddr0_5 addr0_5 0 0
Vaddr0_6 addr0_6 0 0
Vaddr0_7 addr0_7 0 0
Vaddr0_8 addr0_8 0 0
Vaddr0_9 addr0_9 0 0
Vaddr1_0 addr1_0 0 0
Vaddr1_1 addr1_1 0 0
Vaddr1_2 addr1_2 0 0
Vaddr1_3 addr1_3 0 0
Vaddr1_4 addr1_4 0 0
Vaddr1_5 addr1_5 0 0
Vaddr1_6 addr1_6 0 0
Vaddr1_7 addr1_7 0 0
Vaddr1_8 addr1_8 0 0
Vaddr1_9 addr1_9 0 0
Vdin0_0 din0_0 0 PWL(0n 1.8 13n 1.8 13.005n 0 23n 0 23.005n 1.8 33n 1.8 33.005n 0)
Vdin0_1 din0_1 0 PWL(0n 0 13n 0 13.005n 1.8 23n 1.8 23.005n 0 33n 0 33.005n 1.8)
Vdin0_2 din0_2 0 PWL(0n 1.8 13n 1.8 13.005n 0 23n 0 23.005n 1.8 33n 1.8 33.005n 0)
Vdin0_3 din0_3 0 PWL(0n 0 13n 0 13.005n 1.8 23n 1.8 23.005n 0 33n 0 33.005n 1.8)
Vdin0_4 din0_4 0 PWL(0n 1.8 13n 1.8 13.005n 0 23n 0 23.005n 1.8 33n 1.8 33.005n 0)
Vdin0_5 din0_5 0 PWL(0n 0 13n 0 13.005n 1.8 23n 1.8 23.005n 0 33n 0 33.005n 1.8)
Vdin0_6 din0_6 0 PWL(0n 1.8 13n 1.8 13.005n 0 23n 0 23.005n 1.8 33n 1.8 33.005n 0)
Vdin0_7 din0_7 0 PWL(0n 0 13n 0 13.005n 1.8 23n 1.8 23.005n 0 33n 0 33.005n 1.8)
Vvccd1 vccd1 0 1.8
Vvssd1 vssd1 0 0
Cdout0_7 dout0_7 0 0.0069p
Cdout0_6 dout0_6 0 0.0069p
Cdout0_5 dout0_5 0 0.0069p
Cdout0_4 dout0_4 0 0.0069p
Cdout0_3 dout0_3 0 0.0069p
Cdout0_2 dout0_2 0 0.0069p
Cdout0_1 dout0_1 0 0.0069p
Cdout0_0 dout0_0 0 0.0069p
Cdout1_7 dout1_7 0 0.0069p
Cdout1_6 dout1_6 0 0.0069p
Cdout1_5 dout1_5 0 0.0069p
Cdout1_4 dout1_4 0 0.0069p
Cdout1_3 dout1_3 0 0.0069p
Cdout1_2 dout1_2 0 0.0069p
Cdout1_1 dout1_1 0 0.0069p
Cdout1_0 dout1_0 0 0.0069p

* data set by initial condition (no write cycles): row 0, column 8*b holds 1 for even b, 0 for odd b
.ic v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c0.q)=1.8 v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c0.q_bar)=0
.ic v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c8.q)=0 v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c8.q_bar)=1.8
.ic v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c16.q)=1.8 v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c16.q_bar)=0
.ic v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c24.q)=0 v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c24.q_bar)=1.8
.ic v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c32.q)=1.8 v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c32.q_bar)=0
.ic v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c40.q)=0 v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c40.q_bar)=1.8
.ic v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c48.q)=1.8 v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c48.q_bar)=0
.ic v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c56.q)=0 v(x1.xbank0.xbitcell_array.xbitcell_array.xbit_r0_c56.q_bar)=1.8
.save v(clk0) v(dout0_0) v(dout0_1) v(dout0_2) v(dout0_3) v(dout0_4) v(dout0_5) v(dout0_6) v(dout0_7)
.tran 50p 12n
.meas tran clk_fall1 WHEN v(clk0)=0.9 FALL=1
.meas tran d0_fall1 TRIG v(clk0) VAL=0.9 FALL=1 TARG v(dout0_0) VAL=0.9 CROSS=1 TD=10n
.meas tran d1_fall1 TRIG v(clk0) VAL=0.9 FALL=1 TARG v(dout0_1) VAL=0.9 CROSS=1 TD=10n
.meas tran d2_fall1 TRIG v(clk0) VAL=0.9 FALL=1 TARG v(dout0_2) VAL=0.9 CROSS=1 TD=10n
.meas tran d3_fall1 TRIG v(clk0) VAL=0.9 FALL=1 TARG v(dout0_3) VAL=0.9 CROSS=1 TD=10n
.meas tran d4_fall1 TRIG v(clk0) VAL=0.9 FALL=1 TARG v(dout0_4) VAL=0.9 CROSS=1 TD=10n
.meas tran d5_fall1 TRIG v(clk0) VAL=0.9 FALL=1 TARG v(dout0_5) VAL=0.9 CROSS=1 TD=10n
.meas tran d6_fall1 TRIG v(clk0) VAL=0.9 FALL=1 TARG v(dout0_6) VAL=0.9 CROSS=1 TD=10n
.meas tran d7_fall1 TRIG v(clk0) VAL=0.9 FALL=1 TARG v(dout0_7) VAL=0.9 CROSS=1 TD=10n
.end
