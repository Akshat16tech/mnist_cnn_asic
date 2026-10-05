# Correction to docs/evidence/sram_trim_read_2026-10-05: both runs ended the same way; root cause not found

The earlier README lists each run separately and does not say what the two have in common. From its own files
(trimmed_run/ and final_run/: result.csv, mem.log, *.time), summarized in onset.csv here:

| Run | rc | Wall (s) | Peak (kB, GNU time) | Last 30 s sample under 1 GB | First sample at or over 1 GB |
|---|---|---|---|---|---|
| trimmed t50_06 (.tran 50p 6n, writes then read, all nodes kept) | 1 | 1208 | 2992180 | 23:19:41 (683664 kB) | 23:06:10 (1066776 kB) |
| final f_read (.tran 50p 12n, data by .ic, only clk0/dout saved, raw to disk) | 1 | 1207 | 2992444 | 23:34:33 (926760 kB) | 23:35:03 (1268224 kB) |

Both runs ended with ngspice failing to allocate memory at the 3 GB virtual limit after almost the same wall time and
with almost the same peak, although the decks, the simulated span and the saved data differ. Memory stayed near
0.68 to 0.69 GB for most of each run and then rose to the limit within minutes. The root cause was not found and was
not investigated further (a side analysis capped at one hour under the project rules). It is therefore not known
whether the failure depends on simulated time, on a solver event, or on wall time; the earlier conclusion (one read
is not affordable on this laptop as set up) stands, and so does the bounded-scaling fallback.
