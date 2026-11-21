# Assertions bound into the RTL of record, each proven to fire

tb/test_assert binds mnist_asserts (assertions.sv) into mnist_cnn_top and runs the layer scoreboard (tb/test_scoreboard) on image 0 with Verilator --assert. v05.sh builds five variants: the clean design and one canary per assertion, where a CANARY_* define tightens that assertion's limit.

| assertion | property | canary | result (results.txt, key_lines.txt) |
|---|---|---|---|
| A_STATE | fsm_state at most 9 (DONE) | limit 8 | fires at DONE, fsm_state 9 |
| A_WLOADED | w_loaded at most 14,344 | limit 14,343 | fires, w_loaded 14,344 |
| A_CLIP | every feature buffer write at most 127 (ReLU clip) | limit 63 | fires, value 65 |
| A_BHOLD | B stays valid until BREADY | antecedent without the BREADY term | fires |
| A_RHOLD | R stays valid and stable until RREADY | none | not exercised (see below) |

Clean run: PASS, every assertion holds over a full inference, and the scoreboard matches every layer. Each canary: FAIL with its own message.

The host in this testbench keeps BREADY and RREADY high, so the two AXI hold properties are never triggered in the clean run; the randomized host with stalls exercises them. Buffer-collision and read-before-write assertions are not written yet.
