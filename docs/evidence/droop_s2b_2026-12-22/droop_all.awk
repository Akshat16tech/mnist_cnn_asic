/^Sequential /{flop_w=$5} /^Clock /{clock_w=$5} END{period=15.5e-9; vdd=1.8; decap=4.427e-9; sram_e=44*9.389093e-12; clock_e=clock_w*period; flop_e=flop_w*period
  printf "per clock pJ: sram %.3f clock %.3f flop %.3f total %.3f\n", sram_e*1e12, clock_e*1e12, flop_e*1e12, (sram_e+clock_e+flop_e)*1e12
  edge_e=(sram_e+clock_e+flop_e)/2; printf "even split: edge pJ %.3f charge pC %.3f droop mV %.2f\n", edge_e*1e12, edge_e/vdd*1e12, edge_e/vdd/decap*1e3
  edge_e=(sram_e+clock_e)/2+flop_e; printf "flops on rising edge: edge pJ %.3f charge pC %.3f droop mV %.2f\n", edge_e*1e12, edge_e/vdd*1e12, edge_e/vdd/decap*1e3}
