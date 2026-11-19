# Counts of record for the s2b layout

counts.sh reads the run folders p119_final_t1550 and p119_final_t1550_s2b and the repo, and changes nothing. counts.txt is its output, with each command above its result.

The run's resolved.json is dated 2026-10-28 19:36. The last commit that touches rtl/ is 0c99b5e (27 Oct), rtl/ tree 568846fc. rtl_and_sdc_of_record.txt shows that this tree is the one recorded as ede98fd, and names the two SDC files the run read.

The synthesis netlist and the final netlist both have 2,753 flops.

There are 2,387 hold cells after the post-CTS resizer (step 36) and 2,810 after the post-GRT resizer (step 43), the same 2,810 as in the final netlist. Of the 2,810, 2,779 are dlygate4sd3_1, 15 clkbuf_4, 6 clkbuf_8, 5 buf_4, 4 buf_2 and 1 buf_6.

The final DEF places 615 diode_2, 22,782 tapvpwrvgnd_1, 22,218 fill_1 and 3,702 fill_2, and 68,489 decap_12, 14,554 decap_6, 9,712 decap_3, 5,577 decap_4 and 5,125 decap_8, 103,457 decap cells in all.

The first 16 characters of the sha256 are 23871c2910780f15 for the final netlist and be593eb9765b4790 for the final DEF.

All counts are regex counts on the netlist and DEF text. The regex for each is in counts.txt.
