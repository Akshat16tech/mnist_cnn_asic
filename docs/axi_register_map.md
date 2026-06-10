# AXI4-Lite Register Map — mnist_cnn_top

Base address: 0x00

| Offset | Name       | Width | R/W | Reset | Description                                      |
|--------|------------|-------|-----|-------|--------------------------------------------------|
| 0x0    | CONTROL    | 32    | W   | 0x0   | Bit[0]: write 1 to start inference               |
| 0x4    | STATUS     | 32    | R   | 0x0   | Bit[0]: done, Bit[1]: busy                       |
| 0x8    | PIXEL_DATA | 32    | W   | 0x0   | Bits[7:0]: pixel byte — write triggers img_wr_en |
| 0xC    | PIXEL_ADDR | 32    | W   | 0x0   | Bits[9:0]: pixel write address (0 to 783)        |
| 0x8    | RESULT     | 32    | R   | 0x0   | Bits[3:0]: predicted class (0-9)                 |

Note: offset 0x8 is write-only for pixel data and read-only for inference result.
The R/W direction is determined by the AXI transaction type (write channel vs read channel).

## Usage

1. Write pixel address to 0xC (0 to 783)
2. Write pixel byte to 0x8 — this latches the data and pulses img_wr_en
3. Repeat steps 1-2 for all 784 pixels
4. Write 0x1 to 0x0 to start inference
5. Poll 0x4 until Bit[0]=1
6. Read 0x8 — Bits[3:0] are the predicted digit
