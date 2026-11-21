"""Energy per inference from per-phase window power and phase clock counts.
Usage: python3 energy_phases.py OLD_POWER_DIR NEW_DIR
OLD_POWER_DIR is activity_power_s2b_2026-11-18/power (pw_load, conv1, pool1, conv2, fc1);
NEW_DIR holds pw_pool2.log and pw_fc2.log. Phase clocks: fsm_phase_clocks_s2b_2026-11-21."""
import re
import sys

T = 15.5e-9
old, new = sys.argv[1:3]
CLK = {"load": 2449, "conv1": 95992, "pool1": 5414, "conv2": 217316,
       "pool2": 1606, "fc1": 24369, "fc2": 470, "argmax": 11}
SRC = {"load": old + "/pw_load.log", "conv1": old + "/pw_conv1.log", "pool1": old + "/pw_pool1.log",
       "conv2": old + "/pw_conv2.log", "pool2": new + "/pw_pool2.log", "fc1": old + "/pw_fc1.log",
       "fc2": new + "/pw_fc2.log", "argmax": new + "/pw_fc2.log"}


def total(path):
    s = open(path).read()
    v = s[s.index("BEGIN_VCD"):s.index("END_VCD")]
    return float(re.search(r"^Total\s+\S+\s+\S+\s+\S+\s+(\S+)", v, re.M).group(1))


p = {k: total(f) for k, f in SRC.items()}
e = 0.0
print("phase clocks mW uJ source")
for k in CLK:
    ek = CLK[k] * p[k] * T
    e += ek
    print(f"{k} {CLK[k]} {p[k]*1e3:.3f} {ek*1e6:.4f} {SRC[k].rsplit('/', 1)[1]}")
n = sum(CLK.values())
print(f"clocks {n}")
print(f"total_uJ {e*1e6:.4f}")
print(f"average_mW {e/(n*T)*1e3:.4f}")
standin = (CLK["pool1"] + CLK["pool2"]) * p["pool1"] + CLK["load"] * p["load"] + CLK["conv1"] * p["conv1"] \
    + CLK["conv2"] * p["conv2"] + (CLK["fc1"] + CLK["fc2"] + CLK["argmax"]) * p["fc1"]
print(f"with_standins_uJ {standin*T*1e6:.4f}")
