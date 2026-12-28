# Hashes of the libraries the signoff run read

The signoff run read its cell libraries, SRAM library and SRAM LEF from PDK build 0fe599b2. hashes.tsv has the md5 and sha256 of these 5 files.

A second build, 78b7bc32, is on the same machine, and the sky130A link pointed to it when this folder was made. Its SRAM files are the same, and its three cell libraries differ. The SS library differs in 12 places, none of them in a delay, transition or constraint table. hash_pdk_v2.py made the table, and facts.txt has the source of each statement.
