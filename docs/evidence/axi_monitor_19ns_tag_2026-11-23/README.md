# AXI4-Lite protocol monitor against the 19 ns tag slave

`tb/test_axi/test_axi_protocol.py` (protocol monitor plus scoreboard, 4 tests, Icarus) run
unchanged against two copies of `rtl/axi/axi_lite_slave.v`: the slave of record and the slave
at tag signoff-19ns-2026-10-15. `Makefile_current` and `Makefile_19ns_tag` are the two builds;
the two port lists are identical.

Slave of record (`excerpts/current_slave_summary.txt`): TESTS=4 PASS=4 FAIL=0.

Slave at the 19 ns tag (`excerpts/slave_19ns_tag_summary.txt`): TESTS=4 PASS=1 FAIL=3.

- random traffic seed 1: the protocol monitor fires (assert at line 168): cycle 949, R dropped
  or changed before RREADY.
- random traffic seeds 2 and 3: the scoreboard fires (assert at line 169): the pixel writes
  seen differ from the writes sent.
- test_monitor_catches_violations passes on both slaves.
