# 4-state RTL X check, 50 images (s2b RTL)

`tb/test_rtlx/run_x.sh` and `tb/test_rtlx/tb_rtlx.v`, unchanged from rtl_xcheck_s2b_2026-11-21,
under Icarus with ADDR_SHADOW on images 0 to 49 (`scripts/v07.sh` for image 0, `scripts/v07b.sh`
for 1 to 49; input hashes in `inputs.sha256`). Icarus is 4-state and the SRAM model has no initial
block, so every SRAM word starts at X. The loop stops at the first image that is not a MATCH
with x_reads=0 and 0 SHADOW MISMATCH lines.

Result (`excerpts/run_lines.txt`): 50 of 50 images MATCH the expected digit, x_reads=0 (no X seen
by the host on any AXI read), 0 SHADOW MISMATCH lines.

X registers (`xlist_all.txt`, from the testbench's list of 65 registers): after reset 4 hold an X
bit on every image (u_img_buf.rd_data, u_feat_buf.rd_data, u_weight_buf.rd_data,
u_feat_buf.rd_sel_q); at done 2 on every image (u_img_buf.rd_data and u_feat_buf.rd_data, the
read-data registers of the image and feature buffers). Why these two end at X is not traced; the
host reads no X on any image.

Run note: the first pass over images 1 to 49 stopped at image 26 on a 2,000 MB disk cap (each sim
log is 78,711,455 bytes of SRAM read lines); images 26 to 49 were rerun (`excerpts/runs_log.txt`).
