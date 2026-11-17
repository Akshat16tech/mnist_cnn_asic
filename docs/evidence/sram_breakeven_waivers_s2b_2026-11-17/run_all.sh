for v in ss_x2 ss_x3 ss_x5 ss_x10 ff_tt ff_p0.05 ff_p0.10 ff_p0.15; do
  /usr/bin/time -v prlimit --as=4500000000 timeout 1800 openroad -no_init -no_splash -exit /home/ak_4682/s309_sram_2026-11-17/tcl/$v.tcl < /dev/null > /home/ak_4682/s309_sram_2026-11-17/log/$v.log 2> /home/ak_4682/s309_sram_2026-11-17/log/$v.time; echo "$v rc $?"
done
