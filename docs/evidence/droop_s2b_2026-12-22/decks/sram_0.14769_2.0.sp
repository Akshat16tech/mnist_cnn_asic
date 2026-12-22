* lumped block droop, one edge
VS s 0 DC 0
RG s n 0.14769
CD n 0 4.4273n IC=0
IL n 0 PWL(0 0 1n 0 2.0000n 0.114756 3.0000n 0 30n 0)
.tran 2p 15n 0 2p UIC
.meas tran vmin MIN v(n)
.end
