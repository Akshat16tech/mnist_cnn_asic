# Why the Magic GDS draws the placement boundary at twice the die (2026-10-02)

Finding being explained (signoff_checks_eco2_2026-09-30/README.txt): final/gds, the Magic stream-out
of so_ef854d9_eco2, draws its prBoundary box (layer 235/4) at 0 to 4,400 um, twice the 2,200 um die;
the .mag has magscale 1 2 and "string FIXED_BBOX 0 0 880000 880000". That README says the cause was
not investigated; this folder supersedes that line.

Cause: OpenLane 2.3.10's scripts/magic/def/mag_gds.tcl (MAGIC_ZEROIZE_ORIGIN false, as in this run)
does "box <DIE_AREA in um>" and then "property FIXED_BBOX [box values]". In Magic 8.3.621, box values
returns internal units (0.005 um under sky130's magscale 1 2), while the FIXED_BBOX property takes
lambda (0.01 um) and is scaled by 2 when set. Every boundary set this way is twice its size. The
SRAM's own FIXED_BBOX in the same log (182120 x 178584 against a LEF size of 455.3 x 446.46 um) is
doubled the same way.

Reproduction (t.tcl, t.log): a 2,200 um box gives box values 0 0 440000 440000 before and after
reading the SRAM GDS, so the GDS read and its "units rescaled by factor of 5 / 1" message are not the
cause; FIXED_BBOX set from those values reads back as 0 0 880000 880000.

Fix tested (fix.tcl, fix.log, m235.py, m235.txt): two cells, each with a 1 um met1 square, the same
2,200 um box and FIXED_BBOX set, then written to GDS and measured in KLayout.
- bug (values as box values returns them): read back 0 0 880000 880000; GDS 235/4 box 0 to 4,400 um.
- fixhalf (values halved, i.e. converted to lambda): read back 0 0 440000 440000; GDS 235/4 box 0 to
  2,200 um.
The met1 square is 0 to 1 um in both, so only the boundary marker is affected.

Effect on this design: none on the drawn layout. The deliverable is final/klayout_gds, whose 235/4
box is 0 to 2,200 um. LVS ran on the Magic extraction of final/gds, and the KLayout XOR between the
two GDS files is 0 on every drawn layer (it ignores only 235/4 and 81/14, both markers; see
packA/consistency.txt), so the LVS result holds for the shipped GDS. The Magic GDS should not be
shipped as is; the upstream report needs the two-cell reproduction in this folder.

Files: t.tcl, t.log, fix.tcl, fix.log, m235.py, m235.txt, bug.mag, fixhalf.mag, prbtest.mag,
bug.gds, fixhalf.gds, MANIFEST.sha256.
