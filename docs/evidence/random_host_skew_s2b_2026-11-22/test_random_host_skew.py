"""Random AXI4-Lite timing under test_random_host. Write: AW first, W first or both together,
with 1 to 6 cycles between the two channels; each channel's handshake is sampled on its own and
its valid is held one more cycle, as in the original helpers. BREADY is held low 0 to 5 cycles
and RREADY 0 to 5 cycles. The weight stream waits gaps() idle cycles before each word, plus
stalls[word]. RH_SKEW_SEED sets this seed; RH_SEED and RH_IMAGES pass through to the test."""
import os
import random
import cocotb
from cocotb.triggers import RisingEdge
import test_real_mnist as trm

RNG = random.Random(int(os.environ.get("RH_SKEW_SEED", "7")))
ST = {"wr": 0, "together": 0, "aw_first": 0, "w_first": 0, "b_delayed": 0,
      "rd": 0, "r_delayed": 0, "beats": 0}
HEX = os.path.join(os.path.dirname(os.path.abspath(trm.__file__)), "..", "..",
                   "weights", "hex", "weights_all.hex")


async def _write(dut, addr, data, limit):
    mode = RNG.randrange(3)
    lag = RNG.randrange(6)
    ST["wr"] += 1
    ST[("together", "aw_first", "w_first")[mode]] += 1
    dut.s_bready.value = 0
    await RisingEdge(dut.clk)
    av = mode in (0, 1)
    wv = mode in (0, 2)
    if av:
        dut.s_awaddr.value = addr
        dut.s_awvalid.value = 1
    if wv:
        dut.s_wdata.value = data
        dut.s_wvalid.value = 1
    aw = w = False
    aw_drop = w_drop = False
    t = 0
    while True:
        await RisingEdge(dut.clk)
        t += 1
        assert t < limit, "write to 0x%x not accepted" % addr
        if aw_drop:
            dut.s_awvalid.value = 0
            aw_drop = False
        if w_drop:
            dut.s_wvalid.value = 0
            w_drop = False
        if av and not aw and dut.s_awready.value == 1:
            aw = True
            aw_drop = True
        if wv and not w and dut.s_wready.value == 1:
            w = True
            w_drop = True
        if t >= lag and not av:
            av = True
            dut.s_awaddr.value = addr
            dut.s_awvalid.value = 1
        if t >= lag and not wv:
            wv = True
            dut.s_wdata.value = data
            dut.s_wvalid.value = 1
        if aw and w:
            break
    await RisingEdge(dut.clk)
    dut.s_awvalid.value = 0
    dut.s_wvalid.value = 0
    d = RNG.randrange(6)
    if d:
        ST["b_delayed"] += 1
    for _ in range(d):
        await RisingEdge(dut.clk)
    dut.s_bready.value = 1
    t = 0
    while True:
        await RisingEdge(dut.clk)
        t += 1
        assert t < 100000, "no BVALID after write to 0x%x" % addr
        if dut.s_bvalid.value == 1:
            break
    dut.s_bready.value = 0


async def axi_write(dut, addr, data):
    await _write(dut, addr, data, 100000)


async def axi_read(dut, addr):
    ST["rd"] += 1
    dut.s_rready.value = 0
    await RisingEdge(dut.clk)
    dut.s_araddr.value = addr
    dut.s_arvalid.value = 1
    t = 0
    while True:
        await RisingEdge(dut.clk)
        t += 1
        assert t < 1000, "ARREADY not seen for 0x%x" % addr
        if dut.s_arready.value == 1:
            break
    await RisingEdge(dut.clk)
    dut.s_arvalid.value = 0
    t = 0
    while not dut.s_rvalid.value == 1:
        await RisingEdge(dut.clk)
        t += 1
        assert t < 1000, "RVALID not seen for 0x%x" % addr
    d = RNG.randrange(6)
    if d:
        ST["r_delayed"] += 1
    for _ in range(d):
        await RisingEdge(dut.clk)
    val = int(dut.s_rdata.value)
    dut.s_rready.value = 1
    await RisingEdge(dut.clk)
    dut.s_rready.value = 0
    if addr == 0x8:
        cocotb.log.info("SKEW " + " ".join("%s=%d" % kv for kv in ST.items()))
    return val


async def write_weights(dut, gaps=None, stalls=None):
    with open(HEX) as f:
        b = [int(x, 16) for x in f if x.strip()]
    assert len(b) == 14344, len(b)
    stalls = stalls or {}
    for k, i in enumerate(range(0, len(b), 4)):
        w = b[i] | (b[i + 1] << 8) | (b[i + 2] << 16) | (b[i + 3] << 24)
        for _ in range((gaps() if gaps else 0) + stalls.get(k, 0)):
            await RisingEdge(dut.clk)
        await _write(dut, 0x4, w, 4000000)
        ST["beats"] += 1


trm.axi_write = axi_write
trm.axi_read = axi_read
trm.write_weights = write_weights

from test_random_host import test_random_host  # noqa: E402,F401
