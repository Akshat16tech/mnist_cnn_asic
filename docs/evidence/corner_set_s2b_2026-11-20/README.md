# Corner set of s2b, with the cold-slow and hot-fast checks

Signoff STA ran the 9 corners of the flow, min, nom and max RC at ss_100C_1v60, tt_025C_1v80 and ff_n40C_1v95 (pnr/openlane/runs/p119_final_t1550_s2b/11-openroad-stapostpnr). Setup is worst at max_ss (+0.7534 ns) and hold at max_ff (+0.0643 ns).

Two corners outside that set were checked on the same layout:

| Corner | Cell library | Worst setup (ns) | Worst hold (ns) | Source |
|---|---|---|---|---|
| ss, -40 C, 1.60 V (cold-slow) | ss_n40C_1v60 | -1.0869 | -0.2849 (reg to reg +0.8136) | corner_checks_s2b_2026-11-18 |
| ff, 100 C, 1.95 V (hot-fast) | ff_100C_1v95 | +4.4011 | +0.0862 at _29364_/D | ff_100C.tcl, ff_100C.log.txt |

The cold-slow corner fails at 15.5 ns. Its setup reaches zero at 16.5869 ns (-0.0869 ns at 16.5 ns, period_sweep_s2b_2026-11-19), and its negative hold is on an input-to-register path; with the host clock latency measured on the cold tree it is +1.6529 ns and the worst cold hold is +0.8136 ns (cold_host_model_s2b_2026-11-20). The hot-fast corner passes, with the same worst hold endpoint as max_ff and 0.0219 ns more margin.

Both extra corners use the SRAM estimate libraries (SS 1.6 V 100C for the cold run, FF 1.95 V -40C for the hot run); no SRAM library exists for either corner.
