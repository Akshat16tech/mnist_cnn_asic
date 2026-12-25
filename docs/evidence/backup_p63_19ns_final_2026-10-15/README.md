# Backup of the signed-off p63_19ns_eco final/ folder, 2026-10-15

Tar: /mnt/d/mnist_cnn_backup/p63_19ns_eco_final_2026-10-15.tar (outside the repo), 809420800 bytes, sha256 8e352ba4f77728fd5bde285ab5813afd1589ca99c0e84aa15201183a0defd678.
final_files.sha256: sha256 of each of the 36 files in final/ (gds, odb, def, spef, sdc, lib, metrics), taken from the run folder before the tar was written.
Check: tar -df against the run folder reported no difference on 2026-10-15.
Restore: tar -xf the file into a run folder, then sha256sum -c final_files.sha256 from that folder.

Correction, 2026-12-26: the tar is in C:\mnist_cnn_backup on the signoff laptop, not on D:. Its sha256 was read again on that date and is the value above.
