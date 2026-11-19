# Back-to-back RTL run of images 0 to 9

tb/test_top/test_back_to_back.py runs MNIST images one after another with a single reset at the start. B2B_IMAGES picks the images. For each image it writes the pixels, starts, streams the weights and polls STATUS, and it reads the result only after busy has been seen. It then compares the digit with the golden model and logs the first STATUS read after the start, so a result left over from the previous image would show.

Run on 19 Nov with Verilator on the RTL of record (rtl/ tree 568846fc), 10 ns clock:
make -C tb/test_top MODULE=test_back_to_back B2B_IMAGES=0,1,2,3,4,5,6,7,8,9

All 10 digits equal the golden model and the label. The first STATUS read after every start shows busy and not done, so no stale result was read. Each image took 69,525 polls. The run ended at 35,391,490 ns of simulated time and took 268 s.

result.txt has the log lines of the run.
