# Ring floorplan for Stage 2: c40 with a 10 um macro halo and the antenna ECO (2026-10-25)

Five runs and one post-route ECO decided the Stage 2 floorplan. All use the AXI-fixed RTL (875d372) at 19 ns with the
SDCs in syn/. The configs are pnr/openlane/config_ring_c40.json and config_ring_c40_h10.json (1838905), and
archive/pnr_configs/config_ring_c40_p87.json and pnr/openlane/config_ring_c60.json (4a9ba60) for the p87 runs.

| run | layout | setup max_ss | hold min_ff | max-cap max_ss | antenna nets | DRT iterations | PDN-0110 |
|---|---|---|---|---|---|---|---|
| p87_19ns_ring_c40 | v5 rows, 40 um channels, macro halo 20 | +0.9236 | +0.1133 | 44 | 52 | 6 | 26 |
| p87_19ns_ring_c60 | v5 rows, 60 um channels, macro halo 20 | +0.2335 | +0.0851 | 0 | 30 | 11 | 58 |
| p89_19ns_ring_c40 | v6 rows, 40 um channels, macro halo 20 | +2.4419 | +0.0933 | 38 | 45 | 11 | 20 |
| p89_19ns_ring_c40h10 | v6 rows, 40 um channels, macro halo 10 | +2.2199 | +0.1402 | 0 | 52 | 6 | 59 |
| p90_19ns_ring_c40h10_ant | p89_19ns_ring_c40h10 + antenna ECO | +2.2569 | +0.1402 | 0 | 0 | ECO, see below | 59, PDN not rebuilt |

Numbers are from metrics/<run>.json; max-cap and slew pin classes from checks/; PDN-0110 from pdn/.

Max-cap. On p87_19ns_ring_c40 all 44 max-cap pins at max_ss are feature-bank dout1, worst 0.06374 pF on bank 6
against a limit of 0.0276 pF. With FP_MACRO_*_HALO at 20 um on both sides, a 40 um channel between column macros
holds no standard-cell rows, and the first dout1 buffer sits about 200 um from the pin: the feature-bank dout1 net
medians are 73.8 to 227.2 um, read from the routed DEF with a parser whose total equals route__wirelength within
1 um. The 60 um channels of c60 keep 20 um of rows (medians 27.6 to 78.7 um, max-cap 0). Halo 10 on the 40 um layout
gives medians of 17.5 to 76.4 um and max-cap 0 at all 9 corners.

Setup. c60 lost 0.69 ns against p87_19ns_ring_c40 on the same logic cone (_15806_ or4_2, _15776_ or4b_1, _15764_
or4_1): the data part of the path grew from 16.989 to 17.856 ns while launch and capture clock latency moved by less
than 0.13 ns. p89_19ns_ring_c40 differs from p87_19ns_ring_c40 only in the v6 rows (weight banks from y 73.44 to
97.92 um, image buffer from 1539.52 to 1536.80 um) and its setup is 1.52 ns higher, on a different limiting path. The
spread between two runs of one layout is not measured yet (plan item 2.12), so setup differences under about 1.5 ns
between these runs are not used as evidence.

PDN-0110. Each one is a met4 standard-cell strap that stops about 10 um from a macro edge (FP_PDN_*_HALO 10) with a
met5 strap partly over its end, and the via there is dropped. The v5 generator screened only the SRAM ring bands; v6
also screened the top of the weight banks and the bottom of the image buffer, and the PDN-only run
p88_ring_c40_pdn then showed 20 below the weight banks, the side it did not screen. Halo 10 puts such a line in
every channel that now has rows (p88_ring_c40h10_pdn: 59, 12 of them met1 to met4). On p87_19ns_ring_c40, with 26,
check_power_grid reports every VDD and VSS shape connected, static IR at ff 1.95 V is 1.41 mV edge-fed and 0.339 mV
with strap sources (p63: 1.34 and 0.236 mV), and the worst nodes sit more than 150 um from the dropped vias
(ir_p87c40/). The PDN gate is now 0 PDN-0178, 0 PDN-0179, 0 errors and all shapes connected, with PDN-0110 counted.
Both p88 checks and the ECO result pass it.

Antenna. Halo 10 left 52 antenna nets against 45 at halo 20, with 21 violating pins within 30 um of an SRAM against
14. Its worst ratios were 8.08 and 7.77 (partial 3232.50 and 3106.12 against a required 400.00, met3, 15.6 and
11.6 um from feature banks 2 and 6). scripts/eco/antenna_post_route.sh, with the TT library and no swaps or inserts,
rerouted p89_19ns_ring_c40h10 from its post-GRT database: 52 violations after the first route, then 1, 1 and 0 after
three repair loops, 142 diodes added to the 538 already placed, and 0 route DRC markers on every pass (eco/). The
ECO also gives the SRAM input pins a gate area (the 34 input pins of the macro master), so its count includes nets
the flow's own check skips. Signoff resumed from Odb.RemoveRoutingObstructions as p90_19ns_ring_c40h10_ant, which
re-ran the antenna check and reports antenna, KLayout DRC, LVS and XOR at 0 and max-cap 0 at all corners.

Against p89_19ns_ring_c40h10 before the ECO, worst-corner setup went from +2.2199 to +2.2569 ns (max_ss) and
worst-corner hold stayed +0.1402 ns (min_ff). Per corner, hold at max_ss fell from 0.1722 to 0.1278 ns, at nom_ss
from 0.2669 to 0.2294 ns and at min_ss from 0.3382 to 0.3123 ns; setup at the fast and typical corners moved by
0.006 ns or less. With the run-to-run spread unmeasured, changes this small are not read as signal.

Stage 2 continues on config_ring_c40_h10.json (die 2084.08 x 2058.56 um, std-cell utilization 16.3 %), with the
antenna ECO as a step of its flow; 2.10 runs it again on the final layout. Still open on this layout: 18 non-address
max-slew pins at max_ss on p90 (10 SRAM din0, 8 logic) and the 220 SRAM address pins, both for the 2.10 slew ECO;
static IR was measured on p87_19ns_ring_c40, not on p90; route__wirelength in p90's metrics is the pre-ECO value,
copied with the ECO state.

Files: metrics/ (final/metrics.json of the five runs), checks/ (max_ss checks.rpt and max.rpt), pdn/ (PDN step logs
and check_power_grid output), antenna/ (antenna_summary.rpt of the two p89 runs), eco/ (eco.log, antenna and DRC
reports of each pass), ir_p87c40/ (IR, EM and check_power_grid on p87_19ns_ring_c40), scripts/ (the run scripts,
their done files, and the two readers that printed the tables above).
