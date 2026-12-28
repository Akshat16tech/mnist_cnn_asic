# Image 180 at min_ff in interpreted mode, s2b

Image 180 gives digit 1, the expected one, with 0 timing violations, after 3,880 s of simulation.

The compiled simulator stops on this image with signal 11 after about 1,008 s, so this run uses the interpreted mode of OSS-CVC, +interp. result.csv has the run, sim_tail.txt the end of its log, sim_time.txt its time and memory, and inputs.sha256 the hashes of what it read. sim_tail.txt also shows that the SRAM timing checks of the SDF find no match in the SRAM model, so the 0 covers the standard cells and not the SRAMs.
