# Pass line for a sharded run: every image 0 to N-1 once, RTL equal to the INT8 model on all.
# usage: bash tally.sh N shard.csv [shard.csv ...]
set -u
N=$1; shift
cat "$@" | awk -F, -v N="$N" '$1 ~ /^[0-9]+$/ {n++; seen[$1]++; if ($2 == $4) eqpy++; if ($2 == $3) eql++; else miss = miss " " $1}
END {d = length(seen); ok = (n == N && d == N && eqpy == N); printf "%s: %d rows, %d distinct of %d; RTL = INT8 model on %d; RTL = label on %d; label misses:%s\n", (ok ? "PASS" : "FAIL"), n, d, N, eqpy, eql, miss; exit (ok ? 0 : 1)}'
