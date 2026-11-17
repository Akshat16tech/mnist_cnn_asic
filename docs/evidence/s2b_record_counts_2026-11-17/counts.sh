# Counts of record for p119_final_t1550_s2b, read from the run folders and the repo. Read-only.
P=pnr/openlane/runs/p119_final_t1550; S=pnr/openlane/runs/p119_final_t1550_s2b
c() { echo "\$ $1"; eval "$1"; echo; }
c "stat -c '%y' $P/resolved.json"
c "git log -1 --format='%h %ad %s' --date=iso -- rtl"
c "git rev-parse HEAD:rtl"
c "grep -c -E '^\s*sky130_fd_sc_hd__(e?df[a-z]*|sdf[a-z]*|dlx[a-z]*)_[0-9]+ ' $P/06-yosys-synthesis/mnist_cnn_top.nl.v"
c "grep -c -E '^\s*sky130_fd_sc_hd__(e?df[a-z]*|sdf[a-z]*|dlx[a-z]*)_[0-9]+ ' $S/final/nl/mnist_cnn_top.nl.v"
c "for f in $P/36-openroad-resizertimingpostcts/mnist_cnn_top.nl.v $P/43-openroad-resizertimingpostgrt/mnist_cnn_top.nl.v $S/final/nl/mnist_cnn_top.nl.v; do echo \$(grep -c -E '^\s*sky130_\S+\s+hold[0-9]+ ' \$f) \$f; done"
c "grep -o -E '^\s*sky130_\S+\s+hold[0-9]+ ' $S/final/nl/mnist_cnn_top.nl.v | awk '{print \$1}' | sort | uniq -c"
c "grep -o -E ' sky130_(fd|ef)_sc_hd__(decap|fill|tapvpwrvgnd|diode)_[0-9]+ ' $S/final/def/mnist_cnn_top.def | sort | uniq -c"
c "sha256sum $S/final/nl/mnist_cnn_top.nl.v $S/final/def/mnist_cnn_top.def | cut -c1-16"
