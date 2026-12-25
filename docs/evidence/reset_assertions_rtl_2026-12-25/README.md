# Assertions on the reset synchroniser, RTL

rst_asserts.sv is bound to the top level in Verilator 5.048. It checks that rst_synced rises with rst before the next clock edge, is 1 at the first two clock edges after rst falls and 0 from the third, and that the FSM, busy, w_loaded, bvalid and rvalid read 0 after a clock with rst_synced high.

Both normal runs pass: the scoreboard test, and a reset in the middle of a run. Four planted errors (RSTLOW, RSTHOLD, RSTST, RSTASYNC) are each caught by the assertion they target (summary.csv).

This is RTL simulation, so it shows no recovery or removal timing. The assertions are kept here and are not part of tb/test_assert.
