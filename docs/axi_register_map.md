# AXI4-Lite Register Map — mnist_cnn_top

Base address: 0x00 (relative, 4-bit address space)

| Offset | Name    | Width | R/W | Reset | Description |
|--------|---------|-------|-----|-------|-------------|
| 0x0    | CONTROL | 32    | W   | 0x0   | Bit[0]: start — pulse high to begin inference |
| 0x4    | STATUS  | 32    | R   | 0x0   | Bit[0]: done, Bit[1]: busy |
| 0x8    | RESULT  | 32    | R   | 0x0   | Bits[3:0]: predicted class (0–9) |
| 0xC    | IMAGE   | 32    | W   | 0x0   | Bits[9:0]: pixel addr, Bits[17:10]: pixel data (8-bit) |

## Usage Sequence

1. Write 784 pixels via IMAGE register (addr 0x0–0x30F, data 8-bit unsigned)
2. Write 0x1 to CONTROL to start inference
3. Poll STATUS until Bit[0]=1 (done)
4. Read RESULT — Bits[3:0] = predicted digit class
