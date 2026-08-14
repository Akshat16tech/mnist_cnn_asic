# Eliminated hypotheses

### Eliminated hypotheses — do not re-test

- **Conv bias path is NOT the cause of the POOL1 golden mismatch.** Tested against data and ruled
  out. Do not re-open it without new evidence.
- **There is no demonstrated live POOL1 mismatch to explain.** The `POOL1 rtl_count=1752 /
  golden_count=1352 / mismatches=617` figures in `logs/sim_pool1.log` do not survive inspection,
  for two independent reasons, and must not be used as a starting point:
  1. *The count gap is the checker, not the RTL.* `sim_top/test_top.py:172-181` (`conv1_monitor`,
     which fills `pool1_vals`) gates only on `if int(dut.pool_wr_en_r.value) == 1` — no
     `fsm_state` term. `pool_wr_en_r` is driven by the single inline pooling block in
     `mnist_cnn_top.v:359-402` that serves *both* passes, so the list collects POOL1's 1352
     writebacks plus POOL2's 400. 1752 is 1352 + 400 by construction.
  2. *That run predates the fixes.* Every image in it predicts 5 — the AXI-handshake signature
     (commits `4fe712a`, `180a1eb`, `43ef146`) — and it also predates the stale-weights fix
     (`1c1f4ca`) and the `feature_buffer` 4096→8192 fix (`ee6f716`). Image 0 reads
     `label=7 predicted=5 FAIL` there versus `label=7 predicted=7 PASS` in
     `docs/rtl_accuracy_10of10.json` at the identical 328,650 cycles. It also predates the
     current `test_top.py`, whose `ADDR-MAPPED` / `SORTED` diagnostics (lines 328-372) appear
     nowhere in the log.

**Corollary — most of `logs/*.log` is pre-fix.** The directory is gitignored and undated in
content; many files show the every-image-predicts-5 signature. Before citing any simulation log,
check it against `docs/rtl_accuracy_10of10.json` (10/10) or the 497/500 regression in
`docs/DEBUG_JOURNAL.md` D-003. If a log disagrees with those, the log is old, not a finding.

**When comparing pooled activations, use the address-keyed monitor.** `pool_monitor`
(`sim_top/test_top.py:151-169`) keys by the RTL's own `pool_wr_addr_reg`; `conv1_monitor` appends
in arrival order and compares positionally against a channel-major golden file. The RTL writes
pixel-major/channel-minor (`addr = pixel*8 + ch`), so the positional comparison reports a fixed
mismatch set that is invariant to RTL changes — `pool_monitor`'s own docstring records this having
already wasted three RTL edits.

