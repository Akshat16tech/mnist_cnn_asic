# Host interface

Facts from rtl/axi/axi_lite_slave.v and rtl/top/mnist_cnn_top.v on the RTL of record. All channels run on clk. Write and read addresses are 4 bits; the four registers sit at 0x0, 0x4, 0x8 and 0xC.

## Register map

| addr | write | read |
|---|---|---|
| 0x0 | bit 0 = 1 starts an inference (one-cycle ctrl_start) | 0 |
| 0x4 | one 32-bit weight word, 4 int8 weights | bit 0 done, bit 1 busy |
| 0x8 | bits [7:0] pixel value, written at the current pixel address | bits [3:0] result class |
| 0xC | bits [9:0] pixel address | 0 |
| other | accepted, no effect | 0 |

BRESP and RRESP are always OKAY. Read data bits [31:4] are always 0. These 28 bits and the two response fields are 32 of the 41 output bits, each driven by its own tie cell, so the block abstract carries no antenna diffusion on them and OpenLane's antenna-property check reports 32 output pins that might not be driven. Write data bits [31:10] are read only for 0x4.

There is no WSTRB, AWPROT or ARPROT port (rtl/top/mnist_cnn_top.v:9-24), so a host must issue full-word writes only. Every accepted write acts on the full 32 bits: a byte write to 0x0 can start a run, and one to 0x4 loads 4 weights (rtl/axi/axi_lite_slave.v:112-124). The SymbiYosys proof in tb/formal/axi covers this subset of AXI4-Lite.

## Handshake

AW and W are accepted on their own into holding registers. The write takes effect the cycle after both are held and no B response is pending, so one write is in flight at a time and the host must take B before the next write completes. The readies are registered one-cycle pulses. One read is in flight at a time: ARREADY is held low while RVALID is high.

## Weight loading

Each word written to 0x4 is unpacked over 4 cycles, bits [7:0] first, one weight per cycle into the weight SRAM at address w_loaded[10:0]. w_loaded counts weights, not words. The full set is 14,344 weights, 3,586 words.

The AW and W readies for 0x4 stay low (w_block) while a word is unpacking, while the next word would put the loader more than 2,048 weights ahead of the lowest weight still in use, and once 14,344 weights are loaded. Outside the FC layers that lowest address is 0, so the loader holds at 2,048 weights until the FSM reaches FC. A 3,587th word is never accepted. The write channel stays stalled, so start cannot be written either, and only rst clears it.

The FSM enters CONV1 once w_loaded reaches 1,224, starts each FC1 neuron once w_loaded reaches its base plus 400, and each FC2 neuron at its base plus 32.

## Sequence for one image

Read busy before writing start: read 0x4, and write start when bit 1 is 0, no earlier than 5 clocks after busy falls. A start written while busy hangs the run until rst (Misuse, below).

1. For each of the 784 pixels (28 x 28), write the address to 0xC, then the value to 0x8. The address does not auto-increment.
2. Write 1 to 0x0, before any weight. The order for every image is pixels, then start, then weights. Start clears w_loaded, the unpack state and the done bit. Weights written after rst and before the first start are lost. After an image w_loaded stays at 14,344, so a weight word written before the next start is never accepted: the bus stalls until rst (rtl/top/mnist_cnn_top.v:175 and 178, rtl/axi/axi_lite_slave.v:59, 60, 72 and 73). tb/test_hostx shows both on the RTL, the second with w_loaded forced to 14,344 (docs/evidence/directed_hostx_s2b_2026-12-24). After a real image the word is not accepted in 10,000 clocks either, and the next image after rst gives the right digit (docs/evidence/host_rules_s2b_2026-12-27).
3. Write the 3,586 weight words to 0x4 in order. The stall above paces the host.
4. After writing start, poll 0x4 until bit 1 (busy) is 1, and not bit 0 (done): after a dropped start, done still reads 1 from the image before (Misuse, below). Busy at 1 shows that the start was taken. Then poll 0x4 until bit 0 is 1, and read the class from 0x8. There is no interrupt output, so polling is the only way to see that a run has ended. Send the first status read after the write response for start has come back. The done bit is cleared one clock after the start write takes effect, so a read already in flight then can still return the done bit of the previous image (rtl/axi/axi_lite_slave.v:106, 113 and 142; read from the RTL, not simulated).

## Misuse

Measured on the RTL of record (docs/evidence/directed_tests_s2b_2026-11-21), except the row on a start after busy falls and the last two rows. The WSTRB row is read from the RTL, and the last row was simulated with w_loaded forced to 14,344 (docs/evidence/directed_hostx_s2b_2026-12-24):

| Host action | What the block does |
|---|---|
| Write 1 to 0x0 while busy | ctrl_start clears w_loaded and the done bit, but the controller only accepts start in IDLE and keeps running; busy stays 1 and done does not come within 700,000 clocks (about twice a normal run). Only a reset recovers; the next run after reset is correct. |
| Write 1 to 0x0 in the first clocks after busy falls | The controller is still in ST_DONE, which lasts four clocks (rtl/control/fsm_controller.v:579 to 590), and drops the start; busy is then 0 and done is 1. In RTL simulation, 5 trials with 0 errors, a start in clocks 0 to 3 of ST_DONE is lost and one in clock 4 is taken. The state was entered by a deposit, not after a full inference (reset_sweep_rtl_2026-12-28). The dropped start still clears w_loaded, read from the RTL (rtl/top/mnist_cnn_top.v:170 and 188). Host rule: start no earlier than 5 clocks after busy falls, then poll for busy at 1 and not for done. |
| Write 0 to 0x0 | Nothing: STATUS stays 0 and the controller stays in IDLE. |
| Reset during a run | STATUS and RESULT read 0 after reset; the next run is correct. |
| Stop before all 3,586 weight words are sent | The run waits with busy at 1. With 3,000 words sent it was still waiting after 695,256 clocks; a reset recovers, and the next run is correct (directed_tests2_s2b_2026-11-23). |
| Write a pixel to 0x8 while busy | The write is accepted; there is no guard (docs/REDESIGN.md lists one as an option). In the one run tried, pixel address 0 was overwritten before weight word 100: the run finished in 347,636 clocks with digit 7, the digit of the unmodified image (directed_tests2_s2b_2026-11-23). |
| Write with some WSTRB bits 0 | The block has no WSTRB input, so the write acts on all 32 bits (rtl/top/mnist_cnn_top.v:9-24). |
| Write a weight word to 0x4 after an image and before the next start | w_loaded still holds 14,344, so the word is never accepted and the bus stalls until rst (rtl/top/mnist_cnn_top.v:175 and 178). |

## Port timing

From the SDC of record, syn/constraints_t1550.sdc. All values in ns unless stated.

| Item | Value |
|---|---|
| clk | period 15.5; uncertainty 0.5 setup, 0.25 hold; clock transition 0.15; input transition on the clk port 0.15 |
| vclk_host | virtual host clock, period 15.5; source latency 0.9155 early, 3.2996 late |
| AXI inputs: s_awaddr, s_awvalid, s_wdata, s_wvalid, s_bready, s_araddr, s_arvalid, s_rready | input delay 6.0 max, 0.3 min, against vclk_host |
| All outputs | output delay 6.0 max, 0.0 min, against clk; load 0.05 pF |
| rst | input delay 6.0 max, 0.3 min, against clk; false path from the port |
| Other limits | inputs driven by sky130_fd_sc_hd__inv_2; max transition 0.75; max fanout 16; timing derate 0.95 early, 1.05 late |

The vclk_host latencies, 0.9155 and 3.2996 ns, are the flop clock arrival range of p90_19ns_ring_c40h10_ant, early at min_ff and late at max_ss. On s2b the range is 0.9259 to 3.3646 ns (vclk_host_s2b_2026-11-17/latency.txt:10). With the s2b values the worst setup stays +0.7534 ns at max_ss and goes from +0.8889 to +0.8239 ns at min_ss (table.txt:3 in the same folder); the SDC of record keeps the older values. The host is modelled as a flop on a clock tree like this block's. Against that model the lowest output hold slack is 0.1588 ns at max_ff_n40C_1v95 (output_window_s2b_2026-11-17). rst is synchronised inside the block (reset_synchroniser_s2b_2026-11-17).

On the outputs, the parent keeps the hold uncertainty of its clock plus the hold time of its flop at or below 0.1356 ns, or adds delay. That is the slack at max_ff_n40C_1v95 with a load of 0.00955 pF (host_output_load_s2b_2026-12-28). With the 0.05 pF of the SDC it is 0.1698 ns, and -0.0802 ns with 0.25 ns of uncertainty (host_clock_outputs_s2b_2026-12-28). The 0.1588 ns above is at 0.00955 pF, for a host flop with a hold time of -0.0232 ns.

## Clock, reset and supply

The host and the block run on one clock. clk comes from the host, and the AXI4-Lite
ports are timed against vclk_host, a copy of clk (Port timing above). There is no CDC
inside the block, so a host on another clock needs a synchronizer outside it.

rst is active high and asynchronous at the pin. It drives only the SET_B pins of the
two flops in u_rst_sync, which both go to 1; rst_synced falls on the second clock edge
after rst is released, and it is the only reset the rest of the block sees
(reset_synchroniser_s2b_2026-11-17). Hold rst high for at least 8.33 ns. That is the longest SET_B minimum pulse width in the ss_100C_1v60 library for the two flops, at a 5 ns input transition (sky130_fd_sc_hd__ss_100C_1v60.lib:55051 and 55411). The bring-up plan uses 10 clocks with the clock running, a choice and not a measured limit. The release of rst is not timed against clk, and no safe window around the clock edge is specified (WAIVERS.md, W-RSTSYNC).

What the parent chip provides:

| Item | Requirement | Source |
|---|---|---|
| clk period | 15.5 ns or longer | syn/constraints_t1550.sdc:9 |
| clk duty cycle | high for 45 to 55 % of the period; at 55 % the worst SRAM read setup is +1.0968 ns at max_ss | sta_host_duty_s2b_2026-11-19 |
| clk jitter | 0.10 ns or less for setup and 0.05 ns or less for hold; assumed, inside the uncertainty of 0.5 and 0.25 ns | clock_uncertainty_basis_2026-11-19; syn/constraints_t1550.sdc:10 and 11 |
| clk edge at the port | 0.15 ns transition; assumed | syn/constraints_t1550.sdc:53 |
| clk insertion to the flops | 0.9259 ns at min_ff to 3.3646 ns at max_ss on s2b. The SDC has 0.9155 and 3.2996 ns for the host clock, from the 19 ns layout named under Port timing | vclk_host_s2b_2026-11-17; syn/constraints_t1550.sdc:22 and 23 |
| rst polarity | active high, asserted asynchronously | rtl/control/rst_sync.v:9 to 11 |
| rst glitches | none; a pulse of 0.5 ns resets the block in RTL simulation | reset_width_rtl_2026-12-25 |
| rst width | 8.33 ns or longer; 10 clocks with clk running is the chosen length | sky130_fd_sc_hd__ss_100C_1v60.lib:55051 and 55411; VERIFICATION.md, Bring-up plan |
| rst release | not timed against clk (false path); the block leaves reset 2 clocks later, and removal is waived | syn/constraints_t1550.sdc:36; WAIVERS.md, W-RSTSYNC |
| first AXI access | after the 2 clocks of the release; an earlier access is not tested | VERIFICATION.md, Bring-up plan |
| LIB and LEF | the max_ss LIB has 0.0066 pF for rst, with no timing arc and no minimum pulse width; the LEF gate area is 0.6822 um2 for rst and 1.2867 um2 for clk. The limits of clk and rst are the ones in this table | final/lib and final/lef of p119_final_t1550_s2b |

One supply, 1.8 V nominal, timed from 1.60 to 1.95 V at the 9 corners. Operation at
-40 C and 1.60 V is not claimed: setup closes at 16.6 ns, and hold is -0.2849 ns with the
host latency of the SDC (DEC-21).

## Placing the block in a parent chip

No parent chip exists. These are the facts one would need.

| Item | Value | Source |
|---|---|---|
| Size | 2,084.08 x 2,058.56 um | lef_pins_s2b_2026-11-19 |
| Signal pins | 88 on met2, all on the north edge, 23.46 um apart; each LEF pin matches a GDS shape and label | FLOORPLAN.md; lef_gds_pins_s2b_2026-11-20 |
| Pin access | A dummy top reaches all 88 with 0 routing violations. One placement was tried, with the power pins not connected | dummy_top_pin_access_s2b_2026-11-21 |
| Average current in one inference | 23.99 mA at 1.60 V (ss), 22.87 mA at 1.80 V (tt), 22.16 mA at 1.95 V (ff): average power over supply | activity_power_corners_s2b_2026-11-18 |
| Antenna data | 32 tie-driven outputs carry no gate or diffusion area in the LEF | WAIVERS.md, W-TIEANT |
| GDS merge | 156 SRAM sub-cells carry a two-letter prefix that changes with every stream-out, so their names are not fixed | rebuild_compare_s2b_2026-11-18 |
| Timing library | The block Liberty shows more slack than the layout; keep the margins listed in CONSTRAINTS.md | WAIVERS.md, W-BLOCKLIB |
