RTLJ=$HOME/scratch/rtl_equiv/rtl.json
NL=$HOME/mnist_cnn_asic/pnr/openlane/runs/so_ef854d9/06-yosys-synthesis/mnist_cnn_top.nl.v
SYNLOG=$HOME/mnist_cnn_asic/pnr/openlane/runs/so_ef854d9/06-yosys-synthesis/yosys-synthesis.log
PDKF=$HOME/scratch/eqy_nl/formal_pdk.v
TOP=mnist_cnn_top; PORTBIT='s_rdata[0]'; FSMQ='u_fsm.state[4]'; YOSYS=yosys; ABC=yosys-abc
