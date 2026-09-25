"""fc_layer unit tests on the phase 2 interface: real weight_buffer (absolute
address, 2 KB circular window) and real feature_buffer. Expected result is the
raw accumulator, bias + sum(w*a), signed 32-bit; requant is in the FSM."""
import random
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import RisingEdge

CLK_NS = 10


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


async def reset(dut):
    for name in ("start", "w_wr_en", "a_wr_en", "input_len", "neuron_base_addr",
                 "bias_in", "w_wr_addr", "w_wr_data", "a_wr_addr", "a_wr_data"):
        getattr(dut, name).value = 0
    dut.rst.value = 1
    for _ in range(5):
        await RisingEdge(dut.clk)
    dut.rst.value = 0
    await RisingEdge(dut.clk)


async def load_weights(dut, base, w):
    # Same mapping as the top's loader: absolute byte address mod 2048.
    for i, x in enumerate(w):
        dut.w_wr_en.value = 1
        dut.w_wr_addr.value = (base + i) % 2048
        dut.w_wr_data.value = x & 0xFF
        await RisingEdge(dut.clk)
    dut.w_wr_en.value = 0
    await RisingEdge(dut.clk)


async def load_acts(dut, a):
    for i, x in enumerate(a):
        dut.a_wr_en.value = 1
        dut.a_wr_addr.value = i
        dut.a_wr_data.value = x & 0xFF
        await RisingEdge(dut.clk)
    dut.a_wr_en.value = 0
    for _ in range(3):
        await RisingEdge(dut.clk)


async def run_neuron(dut, base, n, bias):
    dut.input_len.value = n
    dut.neuron_base_addr.value = base
    dut.bias_in.value = bias & 0xFFFFFFFF
    dut.start.value = 1
    await RisingEdge(dut.clk)
    dut.start.value = 0
    clocks = 1
    while True:
        await RisingEdge(dut.clk)
        clocks += 1
        if int(dut.done.value) == 1:
            break
        assert clocks < n + 100, f"no done after {clocks} clocks (base {base}, len {n})"
    return sval(dut.out_acc), clocks


def vectors(seed, n):
    rng = random.Random(seed)
    w = [rng.randint(-128, 127) for _ in range(n)]
    a = [rng.randint(-128, 127) for _ in range(n)]
    w[0], w[-1] = -128, 127
    return w, a


async def one_case(dut, base, n, seed, bias):
    w, a = vectors(seed, n)
    await load_weights(dut, base, w)
    await load_acts(dut, a)
    got, clocks = await run_neuron(dut, base, n, bias)
    exp = s32(bias + sum(x * y for x, y in zip(w, a)))
    dut._log.info(f"CASE base={base} len={n} bias={bias} got={got} exp={exp} clocks={clocks}")
    assert got == exp, f"base {base} len {n}: got {got}, expected {exp}"


@cocotb.test()
async def test_fc1_base1224(dut):
    start_clock(dut); await reset(dut)
    await one_case(dut, 1224, 400, 1, -123456)


@cocotb.test()
async def test_fc2_base14024(dut):
    start_clock(dut); await reset(dut)
    await one_case(dut, 14024, 32, 2, 98765)


@cocotb.test()
async def test_window_wrap_base1900(dut):
    start_clock(dut); await reset(dut)
    await one_case(dut, 1900, 400, 3, 4321)


@cocotb.test()
async def test_back_to_back(dut):
    start_clock(dut); await reset(dut)
    n = 400
    wa, a = vectors(4, n)
    wb, _ = vectors(5, n)
    await load_weights(dut, 1624, wa)
    await load_weights(dut, 2024, wb)
    await load_acts(dut, a)
    ga, ca = await run_neuron(dut, 1624, n, 1000)
    gb, cb = await run_neuron(dut, 2024, n, -2000)
    ea = s32(1000 + sum(x * y for x, y in zip(wa, a)))
    eb = s32(-2000 + sum(x * y for x, y in zip(wb, a)))
    dut._log.info(f"CASE b2b A base=1624 got={ga} exp={ea} clocks={ca}; B base=2024 got={gb} exp={eb} clocks={cb}")
    assert ga == ea, f"neuron A: got {ga}, expected {ea}"
    assert gb == eb, f"neuron B: got {gb}, expected {eb}"
