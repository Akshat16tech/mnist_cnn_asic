# Toggle count of u_fsm.rq_prod_r in RTL simulation

RTL 0c99b5e, Icarus 4-state, image 340, through rtl_icarus_v1.sh (sha256 91f6e825). The testbench is the 3 Nov tb_rtlx.v with line 155 changed to dump tb.dut.u_fsm.rq_prod_r from time 0 (tb.diff, sha256 336df773).
Result: digit 3, expected 3, MATCH, x_reads 0, SHADOW MISMATCH 0; 0:44.03 and 9,536 kB (runs.log).
rq_prod_r has 7,378 value changes. Every bit from 23 to 54 rises and falls (counts.txt). Bits 23 to 30 rise 1,650 to 1,871 times each, all different. Bits 31 to 54 rise 1,671 and fall 1,670 times each, all the same: on this image the product never needs more than 31 bits, so bits 31 to 54 only carry the sign.
Bits 23 to 40 are the 18 register-input checks left open in rtl_to_synthesis. Bits 31 to 40 are exercised here only as sign copies.
A first attempt the same day ran without weights_all.hex in the work folder ($readmemh could not open it) and gave a MISMATCH; it is not used.
