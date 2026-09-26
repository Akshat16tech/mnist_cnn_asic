"""conv_engine unit tests on the phase 2 interface: real weight_buffer holding
the conv weights at absolute addresses 0..1223, real image_buffer (conv1) and
feature_buffer bank 1 (conv2). One start computes one output position for four
filters over all channels; expected is bias + sum over channels and 9 taps."""
import random
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge

CLK_NS = 10
NW = 1224
CONV1 = dict(nch=1, stride=0, pw=28, bank=0)
CONV2 = dict(nch=8, stride=169, pw=13, bank=1)
BIAS = [-1000, 2000, -30000, 40000]


def start_clock(dut):
    try:
        clk = Clock(dut.clk, CLK_NS, unit="ns")
    except TypeError:
        clk = Clock(dut.clk, CLK_NS, units="ns")
    cocotb.start_soon(clk.start())


def s32(x):
    x &= 0xFFFFFFFF
    return x - (1 << 32) if x & 0x80000000 else x


def sval(sig):
    v = sig.value
    try:
        return v.to_signed()
    except AttributeError:
        return v.signed_integer


def off(t, pw):
    return (t // 3) * pw + (t % 3)


async def reset(dut):
    for n in ("start", "img_base_addr", "chan_stride", "num_channels", "plane_width", "bank_sel",
              "fb0", "fb1", "fb2", "fb3", "b0", "b1", "b2", "b3",
              "w_wr_en", "w_wr_addr", "w_wr_data", "i_wr_en", "i_wr_addr", "i_wr_data",
              "f_wr_en", "f_wr_bank", "f_wr_addr", "f_wr_data"):
        getattr(dut, n).value = 0
    dut.rst.value = 1
    for _ in range(5):
        await RisingEdge(dut.clk)
    dut.rst.value = 0
    await RisingEdge(dut.clk)


async def write_mem(dut, p, data):
    en, addr, dat = getattr(dut, p + "_wr_en"), getattr(dut, p + "_wr_addr"), getattr(dut, p + "_wr_data")
    for i, x in enumerate(data):
        en.value = 1
        addr.value = i
        dat.value = x & 0xFF
        await RisingEdge(dut.clk)
    en.value = 0
    for _ in range(3):
        await RisingEdge(dut.clk)


async def setup(dut, seed):
    start_clock(dut)
    await reset(dut)
    rng = random.Random(seed)
    W = [rng.randint(-128, 127) for _ in range(NW)]
    IMG = [rng.randint(-128, 127) for _ in range(784)]
    FEAT = [rng.randint(-128, 127) for _ in range(8 * 169)]
    await write_mem(dut, "w", W)
    await write_mem(dut, "i", IMG)
    dut.f_wr_bank.value = 1
    await write_mem(dut, "f", FEAT)
    return W, IMG, FEAT


def expected(W, A, base, fbs, nch, stride, pw):
    out = []
    for fb, b in zip(fbs, BIAS):
        s = b
        for c in range(nch):
            for t in range(9):
                s += W[fb + 9 * c + t] * A[base + c * stride + off(t, pw)]
        out.append(s32(s))
    return out


async def check(dut, tag, W, A, base, fbs, cfg):
    dut.img_base_addr.value = base
    dut.chan_stride.value = cfg["stride"]
    dut.num_channels.value = cfg["nch"]
    dut.plane_width.value = cfg["pw"]
    dut.bank_sel.value = cfg["bank"]
    for i, fb in enumerate(fbs):
        getattr(dut, f"fb{i}").value = fb
    for i, b in enumerate(BIAS):
        getattr(dut, f"b{i}").value = b & 0xFFFFFFFF
    dut.start.value = 1
    await RisingEdge(dut.clk)
    dut.start.value = 0
    clocks = 1
    while True:
        await RisingEdge(dut.clk)
        clocks += 1
        if int(dut.done.value) == 1:
            break
        assert clocks < 1000, f"{tag}: no done after {clocks} clocks"
    got = [sval(getattr(dut, f"out_acc_{i}")) for i in range(4)]
    exp = expected(W, A, base, fbs, cfg["nch"], cfg["stride"], cfg["pw"])
    dut._log.info(f"CASE {tag} base={base} fb={fbs} got={got} exp={exp} clocks={clocks}")
    assert got == exp, f"{tag}: got {got}, expected {exp}"


@cocotb.test()
async def test_conv1_first(dut):
    W, IMG, FEAT = await setup(dut, 11)
    await check(dut, "conv1_first", W, IMG, 0, [0, 9, 18, 27], CONV1)


@cocotb.test()
async def test_conv1_last(dut):
    W, IMG, FEAT = await setup(dut, 12)
    await check(dut, "conv1_last", W, IMG, 25 * 28 + 25, [36, 45, 54, 63], CONV1)


@cocotb.test()
async def test_conv2_first(dut):
    W, IMG, FEAT = await setup(dut, 13)
    await check(dut, "conv2_first", W, FEAT, 0, [72, 144, 216, 288], CONV2)


@cocotb.test()
async def test_conv2_last_bank_cross(dut):
    W, IMG, FEAT = await setup(dut, 14)
    await check(dut, "conv2_last", W, FEAT, 10 * 13 + 10, [936, 1008, 1080, 1152], CONV2)


@cocotb.test()
async def test_back_to_back(dut):
    W, IMG, FEAT = await setup(dut, 15)
    await check(dut, "b2b_conv2", W, FEAT, 5 * 13 + 7, [360, 432, 504, 576], CONV2)
    await check(dut, "b2b_conv1", W, IMG, 14 * 28 + 14, [0, 9, 18, 27], CONV1)
