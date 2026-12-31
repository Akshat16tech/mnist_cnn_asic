# RTL verification, failed 5: the AXI4-Lite slave needed address and data in the same cycle, 2026-10-22

Entry:    AXI slave needed address and data together (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-10-22
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-069, quoted below (other entries named in [brackets])
Final:    verification_passed

State now: W-AXI closed by s2b (docs/WAIVERS.md line 27): s2b is built from the RTL of record, which contains the AXI fix d06d506. The run of record synthesizes 2,753 flip-flops (stat.rpt of p119_final_t1550: dfxtp 2,751 plus dfstp 2), the count this entry gives for the fixed slave. The last sentence of the entry below describes the 19 ns layout of that date.

## Result
A review of rtl/axi/axi_lite_slave.v against the AXI4-Lite channel rules found three gaps. A write completed only when AWVALID and WVALID were high together; a new write was not held back while BVALID waited for BREADY; and ARREADY could rise while RVALID was still high.

## Cause
The testbenches always drive address and data in the same cycle, so no test had failed.

## Change
I wrote the four tests first (AW before W, W before AW, a second write waiting for B, a read held off while R is pending), and all four failed on the old RTL. The fix (d06d506) gives AW and W their own holding registers, commits a write only when B is free, and keeps ARREADY low while RVALID is high. test_axi 8/8, and test_top 50 of 50 before and after. Synthesis goes from 2,715 to 2,753 flip-flops.

## Full entry from the record

A review of rtl/axi/axi_lite_slave.v against the AXI4-Lite channel rules found three gaps. A write completed only when AWVALID and WVALID were high together; a new write was not held back while BVALID waited for BREADY; and ARREADY could rise while RVALID was still high. The testbenches always drive address and data in the same cycle, so no test had failed.

I wrote the four tests first (AW before W, W before AW, a second write waiting for B, a read held off while R is pending), and all four failed on the old RTL. The fix (d06d506) gives AW and W their own holding registers, commits a write only when B is free, and keeps ARREADY low while RVALID is high. test_axi 8/8, and test_top 50 of 50 before and after. Synthesis goes from 2,715 to 2,753 flip-flops. The signed-off layout still has the old slave (DECISIONS.md DEC-13, WAIVERS.md W-AXI).

## Files

tool.png   real lines of the fixed AXI slave: AW and W held in their own registers, the write commits only when B is free
plot.svg   flip-flops after synthesis with the old and the fixed AXI slave (y axis starts at 2,600)
plot.png   same plot, 300 dpi

## Rerun on 2026-12-30 (both versions unpacked from git into /tmp, repo untouched)

| version | commit | result (run.log) |
|---|---|---|
| axi_slave_old | d06d506^ RTL, test_axi.py of d06d506 | TESTS=8 PASS=4 FAIL=4 |
| axi_slave_new | d06d506 | TESTS=8 PASS=8 FAIL=0 |

Failing on the old slave: test_aw_before_w, test_w_before_aw, test_second_write_waits_for_b, test_read_not_overwritten_while_r_pending, the four tests the entry names.
The rerun matches the record. Simulator: Icarus Verilog through cocotb (make WAVES=1).

| file | what | sha256 |
|---|---|---|
| tool_rerun.png | test summaries and failure lines of both run.log files | e936313b00d8e1d4 |
| plot_rerun.svg | pass and fail counts parsed from the TESTS= lines | 037475fa45787314 |
| run logs | axi_slave_old/run.log (a431d3a982ed09f0), axi_slave_new/run.log (45f5fca3aecba15a) | |

Waveform, test_aw_before_w (380 to 550 ns in both runs): the AW handshake completes at 430 ns and the W handshake (wdata 0x5a) at 480 ns on both slaves. The old slave never raises s_bvalid or img_wr_en in that window. The fixed slave raises both at 490 ns. This is the "writes=[] b=0" failure in the old run.log. s_bready is held high by the test in both runs.

| file | what | sha256 |
|---|---|---|
| plot_waveform.svg | AW, W and B channel signals of both runs, parsed from the VCD | 8a78dc8e71750051 |
| waveforms | axi_slave_old/axi_lite_slave.vcd (f7bf336babb3978a), axi_slave_new/axi_lite_slave.vcd (9aefb6378004e198), converted from the .fst with fst2vcd | |

GTKWave view of the same window, printed by the tool from a Tcl script (gtkwave -S t5.tcl axi_lite_slave.vcd, gtkwave::setZoomRangeTimes 380000 550000, gtkwave::/File/Print_To_File PS), then converted with Ghostscript (gs -sDEVICE=png16m -r300 -dEPSCrop). The PNG is rotated to landscape and cropped to the signal rows (the empty page area below them removed), nothing else changed.

| file | from | sha256 |
|---|---|---|
| tool_gtkwave_old.png | axi_slave_old/gtkwave_test5.ps (347063d5c98a52d6), gtkwave_test5.png (5805b592fb360102) | c8425fd2c98b897d |
| tool_gtkwave_new.png | axi_slave_new/gtkwave_test5.ps (51e59ce57d99451c), gtkwave_test5.png (6270be654abb1fac) | 472fa16452008004 |

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md, values: 2,715 / 2,753 | 641367bafca134ed |
| axi_lite_slave.v | repo at 3a3fd70: rtl/axi/axi_lite_slave.v | be67ee67a37feaeb |
| tool.png | rendered from the lines above | 2ee46913ddbcf112 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
