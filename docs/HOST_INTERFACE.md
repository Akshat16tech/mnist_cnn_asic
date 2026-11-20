# Host interface

Facts from rtl/axi/axi_lite_slave.v and rtl/top/mnist_cnn_top.v on the RTL of record. All channels run on clk. Write and read addresses are 4 bits; the four registers sit at 0x0, 0x4, 0x8 and 0xC.

## Register map

| addr | write | read |
|---|---|---|
| 0x0 | bit 0 = 1 starts an inference (one-cycle ctrl_start) | 0 |
| 0x4 | one 32-bit weight word, 4 int8 weights | bit 0 done, bit 1 busy |
| 0x8 | bits [7:0] pixel value, written at the current pixel address | bits [3:0] result class |
| 0xC | bits [9:0] pixel address | 0 |
| other | accepted, no effect | 0 |

BRESP and RRESP are always OKAY. Write data bits [31:10] are read only for 0x4.

## Handshake

AW and W are accepted on their own into holding registers. The write takes effect the cycle after both are held and no B response is pending, so one write is in flight at a time and the host must take B before the next write completes. The readies are registered one-cycle pulses. One read is in flight at a time: ARREADY is held low while RVALID is high.

## Weight loading

Each word written to 0x4 is unpacked over 4 cycles, bits [7:0] first, one weight per cycle into the weight SRAM at address w_loaded[10:0]. w_loaded counts weights, not words. The full set is 14,344 weights, 3,586 words.

The AW and W readies for 0x4 stay low (w_block) while a word is unpacking, while the next word would put the loader more than 2,048 weights ahead of the lowest weight still in use, and once 14,344 weights are loaded. Outside the FC layers that lowest address is 0, so the loader holds at 2,048 weights until the FSM reaches FC. A 3,587th word is never accepted before the next start; the write channel stays stalled.

The FSM enters CONV1 once w_loaded reaches 1,224, starts each FC1 neuron once w_loaded reaches its base plus 400, and each FC2 neuron at its base plus 32.

## Sequence for one image

1. For each of the 784 pixels (28 x 28), write the address to 0xC, then the value to 0x8. The address does not auto-increment.
2. Write 1 to 0x0. Start clears w_loaded, the unpack state and the done bit, so weights written before start are lost.
3. Write the 3,586 weight words to 0x4 in order. The stall above paces the host.
4. Poll 0x4 until bit 0 is 1, then read the class from 0x8.
