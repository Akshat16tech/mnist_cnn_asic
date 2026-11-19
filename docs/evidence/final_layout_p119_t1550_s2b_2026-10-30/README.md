# Signoff log scans of the s2b run

Two scans of pnr/openlane/runs/p119_final_t1550_s2b. MANIFEST.sha256 covers both files.

scans/digest_s2b.txt is a digest of 218 log and report files, 3,687,477 lines. With the 15 benign patterns of the allow list hidden, one pattern is left: 1,584 STA report lines with VIOLATED slack, all in step 11-openroad-stapostpnr. It finds 0 errors and 0 warnings, and LVS "circuits match uniquely" twice.

scans/vbreak_s2b.txt splits those lines by step folder and lists the violators in the checks.rpt of step 11 for each corner. Every violator is max slew on SRAM address pins against the 0.040 ns limit of the SRAM liberty: 220 at each of the three SS corners, 60 at max_tt, 45 at nom_tt, 27 at min_tt and none at the FF corners. The list has no other check type.
