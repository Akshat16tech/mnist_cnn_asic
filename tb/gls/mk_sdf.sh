# Writes a changed copy of an SDF. Args: mode input output [factor].
#   est    multiplies every SRAM IOPATH value by factor (1.93 at SS, 0.62 at FF)
#   rst    raises RECOVERY and REMOVAL of the dfstp flops to 10 ns
#   sram1  raises SETUP of csb1 and addr1[0] of feature SRAM 0 to 15 ns
set -u
m=${1:?mode}; a=${2:?input}; b=${3:?output}; k=${4:-1}
[ -f "$a" ] || { echo "no $a"; exit 1; }
[ -e "$b" ] && { echo "$b exists"; exit 1; }
awk -v m="$m" -v k="$k" '
/\(CELLTYPE /{t = $0} /\(INSTANCE/{i = $0}
m == "est" && t ~ /sram/ && /\(IOPATH /{o = ""; s = $0
  while (match(s, /[0-9]+\.[0-9]+/)) {o = o substr(s, 1, RSTART - 1) sprintf("%.3f", k * substr(s, RSTART, RLENGTH)); s = substr(s, RSTART + RLENGTH)}
  $0 = o s; n++}
m == "rst" && t ~ /dfstp/ && /\((RECOVERY|REMOVAL) /{sub(/\(-?[0-9][-0-9.:]*\)/, "(10.000:10.000:10.000)"); n++}
m == "sram1" && i ~ /u_feat_buf_g_sram_0__u_sram\)/ && /\(SETUP (csb1|addr1\[0\]) /{sub(/\(-?[0-9][-0-9.:]*\)/, "(15.000:15.000:15.000)"); n++}
{print} END{print n + 0, "lines changed" > "/dev/stderr"}' "$a" > "$b"
