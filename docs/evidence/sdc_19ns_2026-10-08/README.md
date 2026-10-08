# Clock period 19 ns in the repository, and the SDC comment rewrite (2026-10-08)

The design was signed off at 19 ns on p63_19ns_eco, but the repository still said 30 ns: CLOCK_PERIOD in
pnr/openlane/config.json and create_clock in syn/constraints.sdc and syn/constraints_pnr.sdc. The period sweep passed
19 ns as overrides (CLOCK_PERIOD and copies of both SDCs, sweep/sdc19 in docs/evidence/period_sweep_2026-10-08).

- Commit bc996bb changes exactly those three values. Both SDC files are then byte-identical to the sdc19 copies the 19 ns
  run read, and config.json matches the run's resolved.json except for dir:: path spelling and 3.0 vs 3 (checks.txt).
- Commit 1b08fe2 rewrites only comments and blank lines in both SDCs with scripts/gen_sdc.py (written 2026-10-01, the
  original is gen_sdc_2026-10-01.py; the changes are the 19 ns clock and input-delay text and the history header).
  The script refuses to write unless the live lines are unchanged; the full previous text of both files and their
  sha256 are in docs/SDC_HISTORY.md. Three rows of docs/SDC_RATIONALE.md now describe 19 ns.
- set_input_delay -max and set_output_delay -max stay at 6.0 ns: 20 percent of 30 ns, 31.6 percent of 19 ns. That is
  the budget the design was signed off with; the input paths are the worst setup group at 19 ns.

Not done here: STA was not rerun, because the live constraint lines equal the files the signed-off run used, byte for
byte. Not assessed: IO_DELAY_CONSTRAINT 20 in config.json (20 percent of the period) no longer equals the 6.0 ns in
the SDC files; whether any flow step still reads it was not checked.
