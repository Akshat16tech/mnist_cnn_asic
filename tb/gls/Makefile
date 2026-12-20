# Gate-level runs of the s2b netlist. Paths are in env.sh, results go to $$OUT.
# make lib | oneflop | run CORNER=... IMG=... TAG=...
CORNER ?= max_ss_100C_1v60
IMG ?= 0
TAG ?= base

.PHONY: lib oneflop run
lib:
	bash build_lib.sh
oneflop:
	bash -c ". ./env.sh; bash one_flop.sh \"$$LIB\" split; bash one_flop.sh \"$$OUT/lib/sky130_fd_sc_hd_tied.v\" recrem"
run:
	bash run_one.sh $(CORNER) $(IMG) $(TAG)
