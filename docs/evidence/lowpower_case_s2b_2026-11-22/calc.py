e = 9.389093e-12; f = 1 / 15.5e-9            # SRAM clk0/clk1 rise and fall energy (TT lib), clock 15.5 ns
print(f"SRAM clock energy per macro per cycle {4*e*1e12:.4f} pJ; 11 macros {11*4*e*f*1e3:.4f} mW (report macro internal 26.6529 mW)")
print(f"leakage 0.2096094 mW of 48.68901 mW = {0.2096094/48.68901*100:.2f} %; liberty 11 x 0.009517 = {11*0.009517:.4f} mW")
print(f"weights 72+1152+12800+320 = {72+1152+12800+320} bytes per image; {14344/5.3882e-3/1e6:.3f} MB/s over 5.3882 ms")
print(f"host writes per image {784*2+3586+1}; FC1 weight wait 11121 clocks = {11121/24369*100:.1f} % of FC1, {11121/347627*100:.1f} % of 347627")
