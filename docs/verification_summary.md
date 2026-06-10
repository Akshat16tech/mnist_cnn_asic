# Verification Summary

All testbenches run with Verilator + cocotb. Every test written against the actual RTL
with no stubs or mocked internals except where noted.

| Testbench  | Tests | Pass | Fail | What it covers                                          |
|------------|-------|------|------|---------------------------------------------------------|
| test_mac   | 7     | 7    | 0    | Pipeline latency, accumulation, signed multiply, stress |
| test_conv  | 5     | 5    | 0    | Done pulse, all-ones, zero-weights, filter base addr    |
| test_fc    | 5     | 5    | 0    | Dot product, negative weights, zero weights, done pulse |
| test_axi   | 4     | 4    | 0    | Write start, read status, read result, backpressure     |
| test_pool  | 3     | 3    | 0    | ReLU clip, 2x2 max pool, 169-group done assert          |

Total: 24/24 PASS. Zero failures.

The debug history for each testbench — what broke on first run and how it was fixed —
is in docs/testbench_debug_log.md.
