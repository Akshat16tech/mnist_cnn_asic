N2="20 x 20 um inside SRAM macro
sky130_sram_1kbyte_1rw1r_8x1024_8
(macro at 70.38, 75.97 um).
Window picked as the one with the
most poly out of a 6 x 6 scan.
The macro uses met1 and met2 here;
met5 above it is the chip PDN."
N4="11 SRAM macros (blue) drawn as
outlines only, as blocks up to the
met4 top. Standard cells not drawn.
met4, via4 and met5 are drawn as
they are in the GDS."
python3 video.py sram_inner 1 out/video/sram_inner_buildup_z1.mp4 "3D build-up: inside an SRAM macro" "$N2" 2>&1 | grep -v WARN | tail -1
python3 video.py die_coarse 40 out/video/die_coarse_buildup_z40.mp4 "3D build-up: whole die, PDN layers and SRAM macros" "$N4" 2>&1 | grep -v WARN | tail -1
