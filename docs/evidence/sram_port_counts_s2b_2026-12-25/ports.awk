# PORT state S clocks C hostlate H sel p0..p21         (p0 is field 9)
/^PORT/ {
   s=$3; c=$5; ph[s]=c
   for (i=0;i<22;i++) { v=$(9+i); t[i]+=v; a[s]+=v }
   if (s>=1 && s<=8) { run+=c; sel+=a[s] }
   printf "TOTAL state %d clocks %d selected_port_cycles %d sram_internal_mW %.4f\n", s, c, a[s], (c>0)? a[s]*2*9.389093/(c*15.5):0
  if (s==6) printf "WAIT fc1 clocks %d feature_reads %d difference %d hostlate %d\n", c, fr(), c-fr(), $7
}
function fr( i,x){ x=0; for(i=8;i<16;i++) x+=$(9+i); return x }
END {
  printf "TOTAL weight_writes %d image_writes %d\n", t[16]+t[17], t[20]
  printf "TOTAL run_clocks %d\n", run
  printf "TOTAL sram_uJ_selected_only %.4f sram_uJ_liberty %.4f\n", sel*2*9.389093e-6, run*22*2*9.389093e-6
}
