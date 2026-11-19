/^Startpoint:/ {s=$2; e=""; t=""; l=""; c=""; a=0}
/^Endpoint:/ {e=$2}
/^Path Type:/ {t=$3}
/clock (clk|vclk_host) \((rise|fall) edge\)/ {ck=$(NF-2) "_" substr($(NF-1),2); if (a==0 && l=="") l=ck; else if (a==1 && c=="") c=ck}
/data arrival time/ {a=1}
/slack \(/ {printf "%s %s launch %s capture %s slack %s %s -> %s\n", FILENAME, t, l, c, $1, s, e}
