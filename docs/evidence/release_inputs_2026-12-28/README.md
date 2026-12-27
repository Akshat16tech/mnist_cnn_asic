# The signoff inputs are the release files

All 30 inputs in docs/release/check_inputs.tsv still have the hash of the release file. The last column of the table says where the input is named. scripts/checks/check_release_inputs.sh repeats the comparison and exits 1 on a difference.

| Table | Exit | FAIL lines |
|---|---|---|
| docs/release/check_inputs.tsv | 0 | 0 |
| wrong hash for the GDS | 1 | 7 |
| wrong path for the DEF | 1 | 2 |
| no rows | 1 | 0 |

The table leaves out the two case-split equivalence runs, whose folders do not name their input.
