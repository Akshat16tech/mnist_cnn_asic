# Pack A names its inputs and reports a failed check

scripts/signoff/pack_a/run.sh writes the sha256 of the database, GDS, netlist and two Liberty files it reads (inputs.sha256, here for p119_final_t1550_s2b), and exits 1 when a check says FAIL.

| Test | Exit | Effect |
|---|---|---|
| run of record | 0 | 5 hashes |
| netlist with one line added | 0 | 1 hash differs |
| GDS and netlist missing | 1 | stops before the checks |
| results.txt with a FAIL line | 1 | reported |
| results.txt without a FAIL line | 0 | passes |

The tests ran the lines before the first check and the last line of the script. The checks between them did not run again and are as they were.
