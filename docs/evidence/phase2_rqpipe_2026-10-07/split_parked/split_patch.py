# s1356: split the requantizer multiply into two registered partial products,
# a registered add, then the clamp. Write stream moves from two to three cycles.
import re, sys
src, dst = sys.argv[1], sys.argv[2]
t = open(src).read()
def die(msg):
    print("PATCH FAIL: " + msg); sys.exit(1)
def lit(old, new, n=1):
    global t
    k = t.count(old)
    if not k == n: die("count %d (want %d) for: %s" % (k, n, old))
    t = t.replace(old, new); print("ok  " + old[:60])
def rx(pat, fn, n=1):
    global t
    t, k = re.subn(pat, fn, t)
    if not k == n: die("regex count %d (want %d): %s" % (k, n, pat))
    print("ok  re " + pat[:56])
lit("act_wr_* outputs are this, two cycles later", "act_wr_* outputs are this, three cycles later")
lit("act_wr_* outputs carry exactly the old write stream, two cycles later.",
    "act_wr_* outputs carry exactly the old write stream, three cycles later.")
lit("reg signed [54:0] rq_prod_r;",
    "reg signed [35:0] rq_pl_r;   // low partial product: unsigned x[15:0] times m\n"
    "reg signed [34:0] rq_ph_r;   // high partial product: signed x[31:16] times m\n"
    "reg signed [54:0] rq_prod_r; // registered sum of the two partial products")
lit("rq_v2, rq_b2, rq_v3, rq_b3;", "rq_v2, rq_b2, rq_v3, rq_b3, rq_v4, rq_b4;")
lit("rq_a2, rq_a3;", "rq_a2, rq_a3, rq_a4;")
rx(r"wire signed \[54:0\] rq_prod\s*=\s*rq_x_r \* rq_ms;", lambda m:
    "wire signed [16:0] rq_xl     = {1'b0, rq_x_r[15:0]};\n"
    "wire signed [15:0] rq_xh     = rq_x_r[31:16];\n"
    "wire signed [35:0] rq_pl     = rq_xl * rq_ms;\n"
    "wire signed [34:0] rq_ph     = rq_xh * rq_ms;\n"
    "wire signed [54:0] rq_sum    = (rq_ph_r <<< 16) + rq_pl_r;")
lit("rq_prod_r <= 55'sd0;", "rq_pl_r <= 36'sd0; rq_ph_r <= 35'sd0; rq_prod_r <= 55'sd0;")
lit("rq_v3 <= 1'b0; rq_b3 <= 1'b0; rq_a3 <= 13'd0;",
    "rq_v3 <= 1'b0; rq_b3 <= 1'b0; rq_a3 <= 13'd0; rq_v4 <= 1'b0; rq_b4 <= 1'b0; rq_a4 <= 13'd0;")
lit("rq_prod_r <= rq_prod;", "rq_pl_r <= rq_pl; rq_ph_r <= rq_ph;\n        rq_prod_r <= rq_sum;")
lit("rq_v3 <= rq_v2; rq_b3 <= rq_b2; rq_a3 <= rq_a2;",
    "rq_v3 <= rq_v2; rq_b3 <= rq_b2; rq_a3 <= rq_a2; rq_v4 <= rq_v3; rq_b4 <= rq_b3; rq_a4 <= rq_a3;")
lit("if (rq_v2) rq_wd <= rq_out;", "if (rq_v3) rq_wd <= rq_out;")
rx(r"(assign act_wr_en\s*=\s*)rq_v3;", lambda m: m.group(1) + "rq_v4;")
lit("rq_v3 ? rq_b3 : wq_bank", "rq_v4 ? rq_b4 : wq_bank")
lit("rq_v3 ? rq_a3 : wq_addr", "rq_v4 ? rq_a4 : wq_addr")
lit("reg sh_v1, sh_v2, sh_b1, sh_b2;", "reg sh_v1, sh_v2, sh_v3, sh_b1, sh_b2, sh_b3;")
lit("reg [12:0] sh_a1, sh_a2;", "reg [12:0] sh_a1, sh_a2, sh_a3;")
lit("reg [7:0] sh_d0, sh_d1, sh_d2;", "reg [7:0] sh_d0, sh_d1, sh_d2, sh_d3;")
lit("sh_d0 <= 8'd0; sh_d1 <= 8'd0; sh_d2 <= 8'd0;",
    "sh_d0 <= 8'd0; sh_d1 <= 8'd0; sh_d2 <= 8'd0; sh_v3 <= 1'b0; sh_b3 <= 1'b0; sh_a3 <= 13'd0; sh_d3 <= 8'd0;")
lit("sh_v2 <= sh_v1; sh_b2 <= sh_b1; sh_a2 <= sh_a1; sh_d2 <= sh_d1;",
    "sh_v2 <= sh_v1; sh_b2 <= sh_b1; sh_a2 <= sh_a1; sh_d2 <= sh_d1;\n"
    "        sh_v3 <= sh_v2; sh_b3 <= sh_b2; sh_a3 <= sh_a2; sh_d3 <= sh_d2;")
key = "if ((act_wr_en === sh_v2)"
if not t.count(key) == 1: die("compare anchor")
i = t.index(key); j = t.index("$finish;", i); seg = t[i:j]
for a, b in (("sh_v2", "sh_v3"), ("sh_a2", "sh_a3"), ("sh_b2", "sh_b3"), ("sh_d2", "sh_d3")):
    if not seg.count(a) == 2: die("compare region %s count %d" % (a, seg.count(a)))
    seg = seg.replace(a, b)
t = t[:i] + seg + t[j:]; print("ok  compare region moved to stage 3")
lit("delayed by two cycles.", "delayed by three cycles.")
RAW = ("// Simulation only (2.5 multiplier split). A read must not hit a write still in the requantizer pipe.\n"
"always @(posedge clk) begin\n"
"    if (rst == 1'b0 && act_rd_en) begin\n"
"        if ((wq_en && wq_bank == act_rd_bank && wq_addr == act_rd_addr) ||\n"
"            (rq_v2 && rq_b2 == act_rd_bank && rq_a2 == act_rd_addr) ||\n"
"            (rq_v3 && rq_b3 == act_rd_bank && rq_a3 == act_rd_addr) ||\n"
"            (rq_v4 && rq_b4 == act_rd_bank && rq_a4 == act_rd_addr)) begin\n"
"            $display(\"SHADOW MISMATCH requant read-before-write t=%0t bank=%0d addr=%0d\", $time, act_rd_bank, act_rd_addr);\n"
"            $finish;\n        end\n    end\nend\n")
rx(r"\n`endif\s*\nendmodule", lambda m: "\n" + RAW + "`endif\n\nendmodule")
open(dst, "w").write(t); print("PATCH OK %d -> %d lines" % (open(src).read().count("\n"), t.count("\n")))
