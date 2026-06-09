# Verification Summary

| Testbench | Tests | Pass | Fail | Notes |
|-----------|-------|------|------|-------|
| test_mac  | 7     | 7    | 0    | Pipeline, accumulation, signed multiply, stress |
| test_conv | 5     | 5    | 0    | Done pulse, all-ones, zero-weights, filter addr |
| test_fc   | 4     | 4    | 0    | Basic, bias, signed, random |
| test_axi  | 4     | 4    | 0    | Write/read, start, result readback |
| test_pool | 3     | 3    | 0    | ReLU clip, 2x2 max pool, 169-group done assert |

Total: 23/23 PASS. Zero failures.
