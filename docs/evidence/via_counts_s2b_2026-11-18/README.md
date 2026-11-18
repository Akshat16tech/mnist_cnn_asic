# Via and physical cell counts on s2b

defcount.py reads final/def/mnist_cnn_top.def (input_sha.txt) and counts via instances and cuts by net class and cut layer (count.txt, 1.60 s). A DEF via counts ROWCOL cuts; a tech via counts one. Power is SPECIALNETS (4 nets), clock is any net whose name contains clk (300 nets), signal is the rest (23,775 nets).

| Cut layer | Via instances | Cuts |
|---|---|---|
| mcon | 84,975 | 84,975 |
| via | 113,886 | 236,198 |
| via2 | 21,244 | 112,978 |
| via3 | 16,612 | 108,346 |
| via4 | 2,660 | 2,660 |

- via4: 2,648 on power and 12 on signal. None of the five via4 definitions has ROWCOL, so each is one 800 nm cut (vias_section.txt).
- The power vias on via, via2 and via3 are arrays of 1 x 9, 1 x 7 and 1 x 7 cuts: 15,289 instances each, 137,601, 107,023 and 107,023 cuts.

The DEF has 176,836 components: decap 103,457, fill 25,920, tap 22,782, diode 615, other 24,062. Decap by master: decap_12 68,489, decap_6 14,554, decap_3 9,712, decap_4 5,577, decap_8 5,125. The earlier figure of 83,778 counts decap_12, decap_3 and decap_4 only; decap_6 and decap_8 add 19,679.
