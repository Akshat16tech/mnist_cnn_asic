# Directed host-interface tests on the RTL of record (2026-11-21)

Question: does the host interface behave as docs/HOST_INTERFACE.md describes in the cases the MNIST accuracy test never reaches: back-to-back runs, slow polling, reset mid-run, a START while busy and a write of 0 to CTRL?

Method: tb/test_top/test_directed.py on the tb/test_top Makefile (Verilator 5.048, cocotb 2.0.1), run with MODULE=test_directed COCOTB_TEST_FILTER=test_directed, build and results outside the repo, under run_guarded. MNIST test images 0 (label 7) and 1 (label 2); expected digits from the Python INT8 model. The test has its own weight loop so CTRL can be written between two weight words. The run used this file before a one-line docstring edit.

Result (run.log, results.xml): TESTS=5 PASS=5 FAIL=0, 207.01 s.

| Test | Result |
|---|---|
| done_pulse_back_to_back | run 0 digit 7 and run 1 digit 2, both equal to the INT8 model; the controller stays in DONE 4 clocks per run; STATUS is 1 after 1,000 idle clocks; the first STATUS read of run 1 is 2 (busy, done cleared); RESULT read 1,000 clocks into run 0 is 0 and into run 1 is 7 |
| slow_poll | STATUS read every 16 clocks: digit 7; STATUS is 1 after 1,000 idle clocks and 2 right after START |
| reset_mid_run | reset 50,000 clocks after start (CONV1, w_loaded 2,048): STATUS 0 and RESULT 0 after reset; the next run gives digit 2 |
| start_while_busy | START written after weight word 400 (CONV1): busy reads 1 three clocks later, no done within 700,000 clocks and 0 STATUS reads with done; reset recovers and the next run gives digit 2 |
| ctrl_zero | a write of 0 to CTRL: STATUS 0 and the controller in IDLE 200 clocks later |

Findings:
- STATUS bit 0 holds done until the next START: 1 after 1,000 idle clocks, 0 after START.
- A START while busy leaves the run stuck with busy at 1 for at least 700,000 clocks, about twice a normal run, until reset. docs/HOST_INTERFACE.md does not say what a START while busy does.
- A write of 0 to CTRL starts nothing.
