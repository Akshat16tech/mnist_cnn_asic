# Host interface, bring-up and debug access

Sources: rtl/axi/axi_lite_slave.v (address decode), rtl/top/mnist_cnn_top.v (ports), tb/test_top/test_real_mnist.py (host sequence), docs/evidence/cycles_per_image_2026-09-27/summary.txt (clock counts, measured on 500 images).

## Register map (AXI-Lite, 4-bit word address, 32-bit data)

| Address | Write | Read |
|---|---|---|
| 0x0 | bit 0 = start | 0 |
| 0x4 | weight stream: one 4-byte word per write; the slave holds the write (back-pressure) while the weight buffer is full | bit 1 = busy, bit 0 = done |
| 0x8 | image pixel data, stored at the address last written to 0xC | bits 3:0 = result class |
| 0xC | image pixel address (10 bits) | not decoded |

Write and read responses are always OKAY (tied constant; see LIM-14).

## Time per image

Clock counts do not depend on the clock rate; the testbench ran at 10 ns, the signoff clock is 19 ns (p63_19ns_eco; 30 ns before 2026-10-08).

| Phase | Clocks | Share | Notes |
|---|---|---|---|
| Reset | 10 | | |
| Image load | 6,272 | 1.8% | 784 pixels x (address write + data write) x 4 clocks per write |
| Start | 4 | | |
| Compute, start to done | 344,335 | 98.2% | measured by polling status (68,866 + 1 polls x 5 clocks) |
| Result read | 4 | | |
| Total | 350,625 | | 6.66 ms per image at 19 ns (350,625 x 19 ns), image load and result read included, about 150 images per second; 10.52 ms at the earlier 30 ns clock |

Compute measured exactly, per controller state (docs/evidence/layer_cycles_2026-10-02): 344,327 clocks from start to done,
the same on every image tested.

Two times per image at 19 ns, by definition: 6.66 ms per image counts every clock of the table above, image load and result read included (350,625 x 19 ns); 6.542 ms is the compute alone, start to done (344,327 clocks; docs/evidence/power_activity_19ns_2026-10-08/README.md).

| State | Clocks | Share |
|---|---|---|
| LOAD (conv1 waits for its weights) | 2,144 | 0.62% |
| conv1 | 95,992 | 27.88% |
| pool1 | 5,414 | 1.57% |
| conv2 | 217,316 | 63.11% |
| pool2 | 1,606 | 0.47% |
| fc1 (8,126 of them waiting for weights) | 21,374 | 6.21% |
| fc2 | 470 | 0.14% |
| argmax | 11 | |

Weights: all 14,344 weight bytes are streamed again for every image (3,586 writes of 4 bytes to 0x4), because the two weight SRAM banks do not hold the whole network. The stream runs in parallel with compute; 14,344 bus clocks if never stalled, net cost 15,465 clocks (+4.61%) per image against the earlier design with weights in logic. The host must sustain about 2.15 MB/s at the 19 ns clock (1.36 MB/s at 30 ns) and honour the write back-pressure; a slow or stalled host lengthens compute (measured 80,561 and 88,864 polls in the slow-host and stalled-host tests, against 68,866).

## Bring-up sequence

1. Supply 1.8 V core (signoff corners cover 1.60 to 1.95 V). The block has no pad ring; it needs a harness that provides a clock pin, a reset pin and an AXI-Lite master.
2. Clock at 19 ns period or slower (52.6 MHz or less); 19 ns is the signoff period.
3. Hold rst high for at least 10 clocks (the testbench value). Assertion is asynchronous; release passes through the 2-flop synchronizer, so the design leaves reset 2 clocks after rst falls.
4. Read 0x4: expect 0 (not busy, not done).
5. For each of the 784 pixels: write the address to 0xC, then the signed 8-bit pixel to 0x8.
6. Write 1 to 0x0 (start), then stream the 3,586 weight words to 0x4, respecting back-pressure.
7. Poll 0x4 until bit 0 (done) is 1, then read the class from 0x8 bits 3:0.
8. First silicon check: run the 500 test images and compare against the RTL results (497 of 500 correct in RTL simulation).

## Debug access and DFT

- Readable internal state: busy, done and the result class only. The image buffer, feature maps, weights and accumulators cannot be read back over AXI.
- No scan chain is inserted and there is no JTAG or debug port. A silicon failure can be seen only as a wrong class or a missing done.
- The cheapest improvement would be an AXI read path into the feature and image SRAMs (address in 0xC, data on a new read address). Scan insertion is a separate, larger step. Both are after signoff and are not in this design.
