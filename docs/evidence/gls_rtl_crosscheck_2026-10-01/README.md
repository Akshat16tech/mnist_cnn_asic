# Gate-level evidence: two follow-up checks (2026-10-01)

## 1. Correction to gls_1img_eco2_2026-09-30/README.md
That README reads the one difference in only.txt (3,506,211 ns) as RTL reading g_sram[0] and
the netlist reading g_sram[1]. The reading is wrong. Both raw logs contain both weight-buffer
reads at 3,506,211 ns, and in each log one of the two lines is cut off and merged with cocotb's
end-of-image message (log_lines.txt): the netlist log loses the g_sram[0] line (line 797,889),
the RTL log the g_sram[1] line (line 797,890). Both simulations read both banks at addr 199.
Each comparison file holds 797,895 lines, and only.txt lists the two complete lines whose
partner in the other log is the damaged one. The SRAM read traces of RTL and netlist are equal.

RTL log: rtl1_icarus_761/rtl1.log, 83,656,033 bytes, kept outside the repository with the
netlist log; sha256 of both in MANIFEST.sha256.

## 2. Netlist digits against the RTL
gls_subset48_eco2_2026-10-01 compares the netlist with the Python golden model. digits.csv adds
the RTL digit for the same 48 images from the 500-image RTL regression
weights_sram_exit_2026-09-26/src/regression_500_d4b43f6.log. rtl/ is unchanged between d4b43f6
and ef854d9, the RTL of the signed-off netlist. 48 of 48 equal, including 3, 5 and 9 on images
340, 449 and 460.
