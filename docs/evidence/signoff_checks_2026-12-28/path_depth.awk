# Cells between the start and the end of each path of an OpenSTA report, buffers included. Prints one line per path: count, kind of start.
/^Startpoint:/ {s = $2; d = 0; done = 0; split("", u); c = 0}
/^Endpoint:/ {e = $2}
done {next}
{p = ""; for (i = 1; i <= NF; i++) if ($i ~ /^\((sky130_|in\)|out\))/) p = $(i - 1)}
p == "" && /data arrival time/ {if (d) {k = (s ~ /u_sram/) ? "SRAM" : (u["in"] ? "input" : "flop"); print c, k} else print "start not found:", s; done = 1; next}
p == "" {next}
{q = p; sub(/\/[^\/]*$/, "", q)}
d == 0 {if (q == s) {d = 1; if (/\(in\)/) u["in"] = 1}; next}
q == s || q == e || (q in u) {next}
{u[q] = 1; c++}
