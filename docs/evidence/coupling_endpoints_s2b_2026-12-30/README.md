# Setup endpoints at max_ss with all coupling doubled

The run of coupling_host_model_s2b_2026-12-29 with the SDC of record, one line per endpoint: slack in ns, startpoint and endpoint of its worst path. Final odb, max SPEF with every coupling capacitor times 2, ss_100C_1v60 cells, SRAM SS 1.6 V 100 C estimate library.

Of 3,102 endpoints, 16 are negative. All 16 paths start at _29279_, the input register of the requantizer multiply. The worst is -0.783830 ns at _29726_/D. The worst path from any other startpoint has +1.126473 ns, _30961_ to _30939_.
