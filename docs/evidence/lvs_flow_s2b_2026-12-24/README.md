# LVS report of the flow, and a repeat of the GDS-level run

Layout p119_final_t1550_s2b, Netgen 1.5.322. Both runs compare a netlist extracted by Magic with the powered netlist (sha256 1e871711309ef3eee8a175a989d4e942d1f8ef993f29892b8ab851a54f6196f5).

| Run | Extracted from | Devices, each side | Nets, each side | Result |
|---|---|---|---|---|
| Step 23 of the flow | the layout database, MAGIC_EXT_USE_GDS false | 24,471 | 24,320 | Circuits match uniquely |
| Repeat on 2026-12-24 | the GDS, extraction of 2026-11-20 | 24,468 | 24,320 | Circuits match uniquely |

lvs_transistor_s2b_2026-11-20 explains the difference of three devices. The repeat read the netlists listed there in large_files.sha256, and its report has the same text as lvs.netgen.rpt.gz in that folder. It took 7:40.66 (minutes and seconds) and 1,389 MB of memory with 4 gate-level simulations running (rerun_time.txt). Magic was not run again.

lvs.netgen.rpt.gz, netgen-lvs.log.gz and lvs_script.lvs are copies from step 23; the report has sha256 30f46a95209f93500d14c79613fac96164367c32b92912dab1a5b95fbe2f6a53 before gzip. rerun_script.lvs is that script with the extracted netlist, the cell netlist and the report path changed.
