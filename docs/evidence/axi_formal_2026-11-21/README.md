# Formal proof of the AXI4-Lite slave rules (2026-11-21)

Files: tb/formal/axi/axi_lite_slave_fv.sv (15 assertions, 4 assumptions, 4 covers) and tb/formal/axi/axi_fv.sby, run on rtl/axi/axi_lite_slave.v (sha16 be67ee67a37feaeb) with SymbiYosys, Yosys 0.65+57 and smtbmc on z3. No RTL change.

Master assumptions: AWVALID, WVALID and ARVALID stay up with a stable payload until their ready. Reset is asserted in the first cycle and is free after that, so a reset in the middle of a transaction is part of the proof.

Slave assertions: B and R keep valid and their payload until ready; BRESP and RRESP are OKAY; all valids and readies are low after reset; no B without an accepted AW and W; at most one write answered and one held; no R without an accepted AR, one read at a time, and no ARREADY while RVALID is high; read data is {28'h0, result_class} at 0x8, busy in bit 1 at 0x4 and 0 elsewhere. Three more assertions tie the transaction counts to the slave's aw_hold and w_hold flags, which the sby script connects with connect -set; they make the induction step go through.

Result (real_sby.log): prove mode, k-induction depth 20, basecase pass and induction pass, so the assertions hold in every reachable state. Cover mode reaches all 4 covers (a B handshake, an R from 0x8, a new AW in the cycle a B is taken, two writes outstanding).

Can it fail: three one-line mutants of the RTL (mutants.diff). BVALID cleared without BREADY fails at step 5 (m_b_drop.log), ARREADY allowed while RVALID is high fails at step 4 (m_ar_while_r.log), read data at 0x8 shifted by one bit fails at step 3 (m_rdata.log).

Rerun: cd tb/formal/axi, then sby -f -d WORKDIR axi_fv.sby prove, and the same with cover. The working folder stays outside the repo.

Not covered: the side effects of a write (pixel, weight word, start bit), which the simulation scoreboard in axi_protocol_monitor_2026-11-21 checks, and liveness (that every request is answered).
