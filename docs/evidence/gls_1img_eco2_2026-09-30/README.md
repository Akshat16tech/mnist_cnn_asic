# Gate-level simulation of the final netlist, one image (2026-09-30)

Question: an earlier gate-level run of image 0 on this netlist stopped partway. Its log has a
START line and no END line (stopped_run.log); the last 400 bytes of its simulation log are in
stopped_run_tail.txt. Does the netlist hang?

Answer: no. The same netlist and test, rerun from 22:13:57, finished with exit status 0 after
971 s wall (966.62 s user, peak RSS 771,092 kB) and 3,506,340 ns simulated. progress.txt shows
simulated time rising at a steady rate to the end. The logs do not record why the first run stopped.

Read trace against RTL: the SRAM read lines of this run and of an RTL run of the same image were
sorted and compared. Both have 797,895 lines and 797,894 match. The one difference is at
3,506,211 ns, after the last done poll (3,506,210 ns, from the clock budget in
cycles_per_image_2026-09-27), during the result read: RTL reads g_sram[0] addr 199 and the
netlist reads g_sram[1] addr 199. The digit is the same. The cause is not traced yet; equivalence
checking of RTL against this netlist should settle it. only.txt holds the two lines.

Files: run_gls.sh, run.log, progress.txt, time.txt, results.xml, only.txt, stopped_run.log,
stopped_run_tail.txt, MANIFEST.sha256. The manifest also lists gls1.log (83,655,233 bytes),
gls.sorted and rtl.sorted, which are kept outside the repository. The path of the RTL log behind
rtl.sorted was not recorded.
