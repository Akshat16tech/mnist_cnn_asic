set -u
# Step 1438: 5.3 smoke test. One MNIST image (index 0) on the signed-off 19 ns netlist (p63_19ns_eco), zero-delay gate-level
# (same models and flags as the Phase 1 harness) with a 19 ns clock; vcd_ctrl dumps one 1,000-clock window 20,000 clocks after
# start (inside conv1). Then OpenROAD power at nom_tt with and without the window's activity. Writes only ~/scratch/s1438.
OUT=$HOME/scratch/s1438; TB=$HOME/mnist_cnn_asic/tb/test_top; RD=$HOME/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco/final
VP=/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
V=${PDK_ROOT:-none}/sky130A/libs.ref/sky130_fd_sc_hd/verilog; WS=20000; WL=1000; IMG=0
[ -e $OUT ] && { echo "STOP: $OUT exists"; exit 1; }
for f in $RD/nl/mnist_cnn_top.nl.v $RD/odb/mnist_cnn_top.odb $RD/spef/nom/mnist_cnn_top.nom.spef $RD/sdc/mnist_cnn_top.sdc $V/primitives.v $V/sky130_fd_sc_hd.v $TB/sram_quiet.v $TB/Makefile.gls $TB/test_real_mnist.py $VP/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib $VP/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib; do [ -s $f ] || { echo "STOP: missing $f"; exit 1; }; done
mkdir -p $OUT; echo $$ > $OUT/sid
log() { echo "$(date '+%F %T') $*" | tee -a $OUT/s1438.log; }
cat > $OUT/vcd_ctrl.v <<'VV'
`timescale 1ns/1ps
// Second top-level for the power runs (5.3). Watches the host bus on mnist_cnn_top's ports, finds the start write
// (address 0x0, data bit 0) and the first status read with done (address 0x4, bit 0), and dumps one window:
// +WS=<clocks after start> +WL=<clocks> +VCD=<file>. Prints the start-to-done clock count.
module vcd_ctrl;
  integer cyc, start_cyc, ws, wl, n;
  reg started, done_seen, dumping, dumped;
  reg [3:0] awa, ara;
  reg [8*240-1:0] vf;
  initial begin
    cyc = 0; start_cyc = 0; started = 0; done_seen = 0; dumping = 0; dumped = 0; awa = 4'hf; ara = 4'hf; ws = -1; wl = 0;
    n = $value$plusargs("WS=%d", ws); n = $value$plusargs("WL=%d", wl);
    if ($value$plusargs("VCD=%s", vf) == 0) vf = "power.vcd";
    $display("VCDCTRL window start %0d length %0d file %0s", ws, wl, vf);
  end
  always @(posedge mnist_cnn_top.clk) begin
    cyc = cyc + 1;
    if (mnist_cnn_top.s_awvalid === 1'b1 && mnist_cnn_top.s_awready === 1'b1) awa = mnist_cnn_top.s_awaddr;
    if (mnist_cnn_top.s_arvalid === 1'b1 && mnist_cnn_top.s_arready === 1'b1) ara = mnist_cnn_top.s_araddr;
    if (started == 1'b0 && mnist_cnn_top.s_wvalid === 1'b1 && mnist_cnn_top.s_wready === 1'b1 && awa == 4'h0 && mnist_cnn_top.s_wdata[0] === 1'b1) begin
      started = 1'b1; start_cyc = cyc; $display("VCDCTRL start at clock %0d, time %0t", cyc, $time);
    end
    if (started == 1'b1 && dumped == 1'b0 && dumping == 1'b0 && ws >= 0 && cyc - start_cyc == ws) begin
      $dumpfile(vf); $dumpvars(0, mnist_cnn_top); dumping = 1'b1; $display("VCDCTRL dump on at clock %0d, time %0t", cyc, $time);
    end else if (dumping == 1'b1 && cyc - start_cyc == ws + wl) begin
      $dumpoff; $dumpflush; dumping = 1'b0; dumped = 1'b1; $display("VCDCTRL dump off at clock %0d, time %0t", cyc, $time);
    end
    if (started == 1'b1 && done_seen == 1'b0 && mnist_cnn_top.s_rvalid === 1'b1 && mnist_cnn_top.s_rready === 1'b1 && ara == 4'h4 && mnist_cnn_top.s_rdata[0] === 1'b1) begin
      done_seen = 1'b1; $display("VCDCTRL done read at clock %0d: start to done %0d clocks, dumped %0d", cyc, cyc - start_cyc, dumped);
    end
  end
endmodule
VV
cat > $OUT/test_power.py <<'PY'
# 5.3 power run: one MNIST image on the gate-level netlist at the signoff clock; vcd_ctrl (second top) dumps the window.
# Env: IMG (index), CLK_NS (clock period in ns), RESULT (CSV line appended: idx,gls,label,golden,sim_ns,wall_s,clk_ns).
import os
import time
import numpy as np
import cocotb
from cocotb.clock import Clock
from cocotb.utils import get_sim_time
from test_real_mnist import run_real_inference, reset_dut, load_mnist, quantize_pixel, golden


@cocotb.test()
async def test_power(dut):
    idx = int(os.environ.get("IMG", "0"))
    clk = float(os.environ.get("CLK_NS", "19"))
    cocotb.start_soon(Clock(dut.clk, clk, units="ns").start())
    await reset_dut(dut)
    imgs, labels = load_mnist(idx + 1)
    params = golden.load_params()
    t0 = time.time()
    s0 = get_sim_time("ns")
    gls = await run_real_inference(dut, imgs[idx], idx)
    sp = [q - 256 if q > 127 else q for q in (quantize_pixel(int(b)) for b in imgs[idx])]
    py, _ = golden.predict(np.array(sp, dtype=np.int64), params)
    line = f"{idx},{gls},{int(labels[idx])},{py},{get_sim_time('ns') - s0:.0f},{time.time() - t0:.1f},{clk}"
    with open(os.environ["RESULT"], "a") as f:
        f.write(line + "\n")
    cocotb.log.info(f"POWER_RESULT {line}")
    assert gls == py, f"gate-level digit {gls} is not the golden-model digit {py}"
PY
log "sim start: image $IMG, 19 ns clock, window +$WS clocks for $WL clocks"
( cd $TB && PYTHONPATH=$OUT:$TB IMG=$IMG CLK_NS=19 RESULT=$OUT/result.csv COCOTB_RESULTS_FILE=$OUT/results.xml timeout 7200 make -f Makefile.gls MODULE=test_power TESTCASE= \
  VERILOG_SOURCES="$V/primitives.v $V/sky130_fd_sc_hd.v $TB/sram_quiet.v $RD/nl/mnist_cnn_top.nl.v $OUT/vcd_ctrl.v" SIM_BUILD=$OUT/sim_build \
  COMPILE_ARGS="-DFUNCTIONAL -DUNIT_DELAY=#1 -s vcd_ctrl" PLUSARGS="+WS=$WS +WL=$WL +VCD=$OUT/w.vcd" ) > $OUT/sim.log 2>&1; rc=$?
log "sim end rc $rc"; grep -h 'VCDCTRL' $OUT/sim.log | tee -a $OUT/s1438.log; log "result: $(cat $OUT/result.csv 2>/dev/null)"
[ -s $OUT/w.vcd ] || { log "STOP: no VCD"; exit 1; }
python3 - $OUT/w.vcd $WL <<'PY' | tee -a $OUT/s1438.log
import sys
p, wl = sys.argv[1], int(sys.argv[2]); first = last = None; n = 0; unit = None; nb = 0
for l in open(p, errors='replace'):
    nb += len(l)
    if unit is None and l.strip() in ('1ps', '1ns', '1fs', '10ps', '100ps', '1s'): unit = l.strip()
    if l.startswith('#'):
        t = int(l[1:]); first = t if first is None else first; last = t
    elif l and l[0] in '01xzbr': n += 1
print('vcd: %.1f MB, timescale %s, first %s last %s, span %s (want %d clocks x 19 ns), value changes %d, bytes per clock %.0f' % (nb / 1e6, unit, first, last, None if first is None else last - first, wl, n, nb / wl))
PY
cat > $OUT/pw.tcl <<TCL
read_liberty $VP/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib
read_liberty $VP/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
read_db $RD/odb/mnist_cnn_top.odb
read_spef $RD/spef/nom/mnist_cnn_top.nom.spef
read_sdc $RD/sdc/mnist_cnn_top.sdc
set_propagated_clock [all_clocks]
puts "BEGIN_VECTORLESS"; report_power -digits 6; puts "END_VECTORLESS"
read_vcd -scope mnist_cnn_top $OUT/w.vcd
if {[catch {report_activity_annotation} e]} { puts "annotation report not available: \$e" }
puts "BEGIN_VCD"; report_power -digits 6; puts "END_VCD"
puts "TCL DONE"
TCL
log "power start"; ( cd $HOME/mnist_cnn_asic && timeout 3600 openroad -no_init -no_splash -exit $OUT/pw.tcl ) > $OUT/pw.log 2>&1; log "power end rc $? done $(grep -c 'TCL DONE' $OUT/pw.log)"
for t in VECTORLESS VCD; do echo "== $t"; sed -n "/^BEGIN_$t/,/^END_$t/p" $OUT/pw.log | grep -E 'Group|Sequential|Combinational|Clock|Macro|Pad|Total|^-' | head -n 9; done | tee -a $OUT/s1438.log
grep -i -E 'annotat|unannot|vcd|warning' $OUT/pw.log | sort | uniq -c | sort -rn | head -n 8 | tee -a $OUT/s1438.log
echo "== SRAM liberty power data: internal_power groups $(grep -c internal_power $VP/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib), leakage lines $(grep -c leakage_power $VP/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib)" | tee -a $OUT/s1438.log
log "S1438 DONE"
