# env16 (FSMQ state[4] -> state[9]: bit 4 took a decode-wire name in this netlist). env15: equivalence of the ede98fd RTL against the final-layout synthesis netlist (p119_final_t1550, 15.5 ns), 10-29.
# Same variables as env14.sh (so_ef854d9 inputs, removed from WSL 10-28; its tar is on the pendrive).
E=$HOME/equiv_ede98fd_2026-10-28; R=$HOME/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550
RTLJ=$E/rtl.json
NL=$(ls $R/*-yosys-synthesis/mnist_cnn_top.nl.v | head -1)
SYNLOG=$(ls $R/*-yosys-synthesis/yosys-synthesis.log | head -1)
PDKF=$E/formal_pdk.v
TOP=mnist_cnn_top; PORTBIT='s_rdata[0]'; FSMQ='u_fsm.state[9]'; YOSYS=yosys; ABC=yosys-abc
