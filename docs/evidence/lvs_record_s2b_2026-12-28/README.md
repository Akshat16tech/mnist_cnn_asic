# Files behind the LVS result, and two checks that can fail

All 14 files behind the LVS result have the recorded sha256 (lvs_clean.log). RECORD.sha256 lists them: the GDS, the netlists and the LVS report of p119_final_t1550_s2b, the setup files of Netgen, the three SRAM views of the PDK, and the two netlists and the report of the transistor-level run.

scripts/checks/lvs_record_check.sh reads the list. With one digit of one hash changed it reports that file and exits 1 (lvs_planted.log). 13 of the 14 files are outside git, so the check passes on the machine that has the runs and not on a clone.

scripts/checks/verify_headline.sh runs the command block of docs/VERIFY.md: 36 PASS, exit 0 (headline_clean.log). With the expected value of the first count in that page changed it gives a FAIL line and exits 1 (headline_planted.log).
