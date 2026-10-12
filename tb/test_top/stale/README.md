# Stale weight file (moved here 2026-10-12)

weights_all_pre_0ae198d.hex is the file that used to sit at tb/test_top/weights_all.hex (sha256 starts
ce33e5b2d5e8d217). It predates commit 0ae198d (2026-08-05), which regenerated the weights from the requantized .npy
files, so it does not hold the weights the design uses. Do not use it.

The weights the RTL, the gate-level runs and the golden model use are in weights/hex/weights_all.hex (sha256 starts
6ea31994e312178c). The testbenches build that path themselves: tb/test_top/test_real_mnist.py line 34 and
tb/test_pool/test_pool.py line 91.

The file is kept, not deleted, so evidence that names the old path can still be followed:
- docs/evidence/sdf_gls_cvc_19ns_2026-10-09 (strike1_stale_weights/): the first SDF gate-level attempt streamed this
  file and returned digit 5 for image 0 instead of 7.
- docs/evidence/repo_cleanup_ls_files.txt: a file listing that includes the old path.
