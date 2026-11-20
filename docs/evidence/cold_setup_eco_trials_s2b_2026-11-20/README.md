# Cold-slow setup on s2b: buffer ECO trials (analysis only)

Corner ss_n40C_1v60 at 15.5 ns with the cold-tree host model (constraints_t1550_cold.sdc from cold_host_model_s2b_2026-11-20), max SPEF, SRAM SS estimate library, propagated clocks. Hold checks use ff_n40C_1v95, the SDC of record and max SPEF. The layout of record is unchanged: every edit here was made in memory and nothing was written back.

## Failing launch registers (results/peel7.txt)

Worst setup -1.0869 ns, TNS -11.3688 ns. Six launch registers, all ending at _29723_/D. With all six false-pathed the worst slack is +0.0005 ns.

| register | Q net | flop | slack (ns) | buffer chain depth | TNS after removing it |
|---|---|---|---|---|---|
| _29279_ | u_fsm.rq_x_r[4] | dfxtp_4 | -1.0869 | 5 | -6.3673 |
| _29444_ | u_fsm.rq_m_r[10] | dfxtp_4 | -0.8458 | 3 | -4.5161 |
| _29443_ | u_fsm.rq_m_r[11] | dfxtp_1 | -0.6712 | 6 | -3.6259 |
| _29439_ | u_fsm.rq_m_r[0] | dfxtp_4 | -0.6541 | 4 | -0.5396 |
| _29293_ | u_fsm.rq_x_r[18] | dfxtp_2 | -0.1407 | 4 | -0.0056 |
| _29440_ | u_fsm.rq_m_r[5] | dfxtp_1 | -0.0044 | 3 | clean, +0.0005 |

## Cause (results/tree2.txt, leaves3.txt, pos4.txt, anat10.txt)

rq_x_r[4] drives a 5-buffer daisy chain (fanout2938 to fanout2934) inside a 70 um area, 3.0429 ns at this corner; the negative leaves all hang on the last buffer. The three rq_m_r paths each cross a 4 to 6 buffer chain and about 24 logic stages to _29723_ (x=605.36 y=1180.48), with or3_2 _19481_ at 1.4217 ns and or4bb_2 _18872_ at 1.7349 ns.

## Trials

Placement parasitics read the worst slack as 0 where SPEF reads -1.0869, so only before/after deltas are used, added to the SPEF slack.

| register | SPEF slack | flatten (flat8) gain | predicted | path collapse (coll11) gain | predicted |
|---|---|---|---|---|---|
| _29279_ | -1.0869 | 1.8151 | 0.7282 | 1.6312 | 0.5443 |
| _29444_ | -0.8458 | 0.0000 | -0.8458 | 0.7783 | -0.0675 |
| _29443_ | -0.6712 | 0.1354 (head fanout 49) | -0.5358 | -0.0092 | -0.6804 |
| _29439_ | -0.6541 | 0.0000 | -0.6541 | 0.3538 | -0.3003 |
| _29293_ | -0.1407 | 0.5337 | 0.3930 | 0.5467 | 0.4060 |
| _29440_ | -0.0044 | 0.4939 | 0.4895 | -0.1050 | -0.1094 |

Flop moves to the load centroid (move10): -0.0321, -0.0308, +0.0110 ns. _29443_ upsized to dfxtp_4: +0.0522 ns. The collapse edit list (results/edits11.txt) has 34 reconnections.

Hold at ff_n40C_1v95: worst +0.0643 ns before and after both edit sets (hold8, hold11); lowest slack from the six registers +0.2018 ns.

## Result

Buffer edits close rq_x_r[4] and rq_x_r[18], and rq_m_r[5] with the flatten. rq_m_r[10] reaches about -0.07 ns, rq_m_r[0] about -0.30 ns, and rq_m_r[11] does not improve. The cold corner is not closed by a hand buffer ECO. Not run: resizer repair_timing at this corner, legal placement and routing of any edit.
