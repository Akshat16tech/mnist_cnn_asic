# Canary: point the testbench's weight stream at a copy with one byte changed. No tests here;
# listed before test_real_mnist so the patched module global is in place when its test runs.
import os
import test_real_mnist as base
base.WEIGHT_HEX = os.environ["CANARY_WEIGHT_HEX"]
assert os.path.isfile(base.WEIGHT_HEX), base.WEIGHT_HEX
