# make pv: hash of the GDS of record, signoff metrics, KLayout DRC and hybrid Magic DRC. Stops with an error at the first one that fails.
# About 25 minutes. Results go to OUT. LVS and antenna enter through the metrics of the run.
# make ppa: area, timing and power of RUN, printed with the metrics.json keys.
# make counts: DRC, LVS, XOR and antenna counts of RUN and the sha256 of its final views, written to OUT/counts.
.RECIPEPREFIX = >
RUN ?= pnr/openlane/runs/p119_final_t1550_s2b
ifndef OUT
OUT := $(HOME)/pv_$(shell date +%Y-%m-%d_%H%M)
endif
PDK ?= $(HOME)/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A
GDS ?= $(RUN)/final/gds/mnist_cnn_top.gds
GDS_SHA256 ?= 1fcb24d6a591cd39beda2079b42b8aed89eec0ac06df544972b762984c313e35
TOP ?= mnist_cnn_top
DECK = $(PDK)/libs.tech/klayout/drc/sky130A_mr.drc
.PHONY: pv pv-hash pv-metrics pv-klayout pv-magic ppa counts
.NOTPARALLEL:
pv: pv-hash pv-metrics pv-klayout pv-magic
pv-hash:
> mkdir -p $(OUT)
> sha256sum $(GDS) $(DECK) > $(OUT)/inputs.sha256
> echo "$(GDS_SHA256)  $(GDS)" | sha256sum -c -
pv-metrics:
> python3 -c "import json, sys; m = json.load(open('$(RUN)/final/metrics.json')); k = ['klayout__drc_error__count', 'magic__illegal_overlap__count', 'antenna__violating__nets', 'antenna__violating__pins', 'design__lvs_error__count', 'design__lvs_unmatched_net__count']; b = [(x, m.get(x)) for x in k if m.get(x) not in (0, '0')]; print('metrics that are not 0:', b); sys.exit(len(b) > 0)"
pv-klayout:
> mkdir -p $(OUT)
> klayout -b -zz -r $(DECK) -rd input=$(GDS) -rd topcell=$(TOP) -rd report=$(OUT)/drc.xml -rd feol=true -rd beol=true -rd floating_metal=false -rd offgrid=true -rd seal=true -rd threads=4 -rd sram_exclude=true > $(OUT)/klayout.log 2>&1
> echo "KLayout DRC items: $$(grep -c '<item>' $(OUT)/drc.xml)"; test -s $(OUT)/drc.xml && test "$$(grep -c '<item>' $(OUT)/drc.xml)" = 0
pv-magic:
> bash scripts/signoff/magic_drc_hybrid.sh $(RUN) $(OUT)/magic_hybrid
ppa:
> bash scripts/report/ppa_table.sh $(RUN)
counts:
> bash scripts/signoff/collect_counts.sh $(RUN)/final $(OUT)/counts
