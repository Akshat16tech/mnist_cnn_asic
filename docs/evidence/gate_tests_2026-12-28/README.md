# Gate tests: a wrong and a clean input for each gate

All 16 cases end as they should (results.txt). Each gate refuses its wrong input and passes the clean one, so a pass of these gates carries information.

| Gate | Wrong input | Exit | Clean input | Exit |
|---|---|---|---|---|
| scripts/run_flow.sh | --overwrite, and a run tag in use | 2, 2 | a new tag | 0 |
| scripts/env_check.sh | another openroad on PATH | 1 | the installed tools | 0 |
| scripts/run_flow_checked.sh | another openroad on PATH, no run starts | 2 | a new tag | 0 |
| scripts/checks/flow_guard.py | config with DIODE_INSERTION_STRATEGY | 1 | the config of record | 0 |
| scripts/checks/magic_log_check.py | an unknown error line, and a run without a Magic log | 1, 1 | an allowed line | 0 |
| scripts/checks/lint/run_lint.sh | a wire that nothing reads | 1 | the RTL | 0 |
| scripts/checks/check_manifests.sh | one changed evidence file | 1 | the repo | 0 |

The two run_flow scripts are tested up to the call of openlane, which a stand-in answers, so no layout run is part of this folder. Planted faults for DRC, LVS and STA are in drc_canary_2026-10-01, lvs_canary_2026-10-02 and sta_canary_2026-10-02, and for the numbers in verify_planted_fault_2026-12-28.

Run: bash scripts/checks/gate_tests.sh OUT_DIR, at the commit in commit.txt. The .out files are the output of each case.
