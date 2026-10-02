# Compute clocks per layer, start to done (2026-10-02)

Question: how many clocks does one inference take from start to done, and where do they go? The
earlier figure (344,335 clocks, cycles_per_image_2026-09-27) comes from the testbench's status
polling, 5 clocks per poll, and has no split by layer.

Method: tb/test_top/test_layer_cycles.py (copied here) runs the RTL (Verilator, the same sources
and testbench protocol as test_real_mnist.py, weights streamed back to back from the start write)
and counts every clock from the controller's first non-IDLE state to its first DONE, by state. FC1
and FC2 clocks spent in SUB_START (a neuron waiting for its last weight byte) and LOAD clocks (conv1
waiting for its first 1,224 weight bytes) are counted as weight-stream waits. Images 0, 340 and
460 (digits 7, 3 and 9, as in the 500-image regression).

Result (summary.txt, layer_cycles.json):
- Start to done: 344,327 clocks on all three images, with identical clocks in every state: the
  schedule does not depend on the data. The polled 344,335 includes the polling loop's detection
  latency; this count is exact.
- conv1 95,992 (27.88 %), conv2 217,316 (63.11 %), fc1 21,374 (6.21 %), pool1 5,414, pool2 1,606,
  fc2 470, argmax 11, LOAD 2,144. The two convolutions take 90.99 % of the time.
- MACs per clock: conv1 0.507, conv2 0.641, fc1 0.599, fc2 0.681; all layers 201,184 MACs in
  344,327 clocks, 0.584 MAC per clock.
- Weight-stream waits: 10,280 clocks (2.99 %): LOAD 2,144, fc1 8,126, fc2 10. Without them, fc1 is
  12,800 MACs in 13,248 clocks.
- At the 30 ns signoff clock: 10.33 ms of compute; with reset, image load, start and result read,
  350,625 clocks per image (HOST_INTERFACE_AND_BRINGUP.md).

Reading: the time is in the convolutions, at well under one MAC per clock, not in the weight
stream; this is where the address-generation and controller rework is aimed.

Files: test_layer_cycles.py, layer_cycles.json, summary.txt, run.log, MANIFEST.sha256.
