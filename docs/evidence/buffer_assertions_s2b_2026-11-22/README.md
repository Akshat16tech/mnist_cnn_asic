# Feature and image buffer assertions (s2b RTL)

`tb/test_assert/assertions.sv` binds `buf_asserts` into `feature_buffer` (2 banks x 8192 words,
13-bit address) and `image_buffer` (1 bank x 1024 words, 10-bit address).

- `a_coll`: a read and a write to the same bank in the same cycle must not use the same address.
- `a_rbw`: every read must hit an address written since reset.

Image 0, Verilator 5.048 with `--assert`, run by `v05b.sh`; one line per variant in `results.txt`.

| Variant | Define | Result |
|---|---|---|
| NONE | none | PASS=1 FAIL=0, 0 assertion errors; scoreboard 0 mismatches (conv1 5,408, conv2 1,936, pool1 1,352, pool2 400) |
| COLL | `CANARY_COLL`: any read during a write fails | FAIL: `A_COLL` in `u_feat_buf` at 1,047,290 ns, write 5407, read 0 |
| RBW | `CANARY_RBW`: odd addresses never marked written | FAIL: `A_RBW` at bank 0, address 1 |

Both assertions are silent on the unchanged design and fire when their rule is broken.
