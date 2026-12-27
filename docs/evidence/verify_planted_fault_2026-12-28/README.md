# A planted wrong number must fail the repo's own checks

The block in docs/VERIFY.md and scripts/checks/check_manifests.sh ran in a clone of 0be6816, first as it is, then with the setup slack changed from 0.7534 to 0.7434 in sta_est_9corner_s2b_2026-10-30/est_v3b/max_ss_100C_1v60.log.

| Input | docs/VERIFY.md | check_manifests.sh |
|---|---|---|
| clean | exit 0, 35 PASS | exit 0, 203 ok |
| slack changed | exit 1, 33 PASS, 2 FAIL (manifest, setup) | exit 1, 202 ok, 1 failed |
| slack changed and the manifest rewritten to match | exit 1, 34 PASS, 1 FAIL (setup) | exit 0, 203 ok |

The last row shows why both checks exist: a manifest accepts a changed file once its hash is rewritten, the number check does not.
