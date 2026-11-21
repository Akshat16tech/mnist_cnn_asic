"""AXI4-Lite protocol monitor and scoreboard for axi_lite_slave under random traffic.

A sampler records every channel once per cycle, on the falling edge after the inputs for the
coming rising edge have settled, so valid and ready in one sample decide that edge's handshake.
check_trace() applies the slave rules to the record:
  B and R: once valid is up it stays up, with its payload unchanged, until ready takes it;
  a B only after a write whose AW and W were both accepted, an R only after an accepted AR;
  no X or Z on the slave outputs after reset.
The scoreboard pairs the k-th AW with the k-th W and checks the side effects in order (pixel
writes at 0x8, weight words at 0x4) and every read value. test_monitor_catches_violations feeds
check_trace() traces with planted faults, so the checks can fail.
"""
import random
import cocotb
from cocotb.clock import Clock
from cocotb.triggers import FallingEdge, ReadOnly, RisingEdge

OUTS = ("s_awready", "s_wready", "s_bvalid", "s_bresp", "s_arready", "s_rvalid", "s_rdata", "s_rresp",
        "img_wr_en", "img_wr_data", "wword_valid", "wword")
INS = ("s_awvalid", "s_awaddr", "s_wvalid", "s_wdata", "s_bready", "s_arvalid", "s_araddr", "s_rready")
RESULT_CLASS = 6


def check_trace(trace):
    """trace: list of dicts, one per cycle, signal name to int (None for X or Z)."""
    bad = []
    aw = w = ar = b_rise = r_rise = 0
    prev = None
    for t, s in enumerate(trace):
        for n in OUTS:
            if s.get(n) is None:
                bad.append(f"cycle {t}: {n} is X or Z")
        if prev is not None:
            if prev["s_bvalid"] and not prev["s_bready"]:
                if not s["s_bvalid"] or not s["s_bresp"] == prev["s_bresp"]:
                    bad.append(f"cycle {t}: B dropped or changed before BREADY")
            if prev["s_rvalid"] and not prev["s_rready"]:
                if not s["s_rvalid"] or not s["s_rdata"] == prev["s_rdata"] or not s["s_rresp"] == prev["s_rresp"]:
                    bad.append(f"cycle {t}: R dropped or changed before RREADY")
            if s["s_bvalid"] and not prev["s_bvalid"]:
                b_rise += 1
                if b_rise > min(aw, w):
                    bad.append(f"cycle {t}: B number {b_rise} with {aw} AW and {w} W accepted")
            if s["s_rvalid"] and not prev["s_rvalid"]:
                r_rise += 1
                if r_rise > ar:
                    bad.append(f"cycle {t}: R number {r_rise} with {ar} AR accepted")
        aw += int(bool(s["s_awvalid"] and s["s_awready"]))
        w += int(bool(s["s_wvalid"] and s["s_wready"]))
        ar += int(bool(s["s_arvalid"] and s["s_arready"]))
        prev = s
    return bad


def scoreboard(trace):
    """Accepted writes and reads in order, against the side effects and the read data."""
    bad = []
    aw_q, w_q, ar_q, pix, wwd, rdat = [], [], [], [], [], []
    for s in trace:
        if s["s_awvalid"] and s["s_awready"]:
            aw_q.append(s["s_awaddr"])
        if s["s_wvalid"] and s["s_wready"]:
            w_q.append(s["s_wdata"])
        if s["s_arvalid"] and s["s_arready"]:
            ar_q.append(s["s_araddr"])
        if s["s_rvalid"] and s["s_rready"]:
            rdat.append(s["s_rdata"])
        if s["img_wr_en"]:
            pix.append(s["img_wr_data"])
        if s["wword_valid"]:
            wwd.append(s["wword"])
    writes = list(zip(aw_q, w_q))
    want_pix = [d & 0xFF for a, d in writes if a == 0x8]
    want_w = [d for a, d in writes if a == 0x4]
    want_r = [RESULT_CLASS if a == 0x8 else 0 for a in ar_q]
    if not pix == want_pix:
        bad.append(f"pixel writes {pix} expected {want_pix}")
    if not wwd == want_w:
        bad.append(f"weight words {wwd} expected {want_w}")
    if not rdat == want_r:
        bad.append(f"read data {rdat} expected {want_r}")
    return bad, len(writes), len(ar_q), len(rdat)


def _val(h):
    v = h.value
    return int(v) if v.is_resolvable else None


async def _start(dut, seed):
    cocotb.start_soon(Clock(dut.clk, 10, unit="ns").start())
    for n, v in (("rst", 1), ("s_awaddr", 0), ("s_awvalid", 0), ("s_wdata", 0), ("s_wvalid", 0),
                 ("s_bready", 1), ("s_araddr", 0), ("s_arvalid", 0), ("s_rready", 1), ("status_done", 0),
                 ("status_busy", 0), ("result_class", RESULT_CLASS), ("w_block", 0)):
        getattr(dut, n).value = v
    for _ in range(3):
        await RisingEdge(dut.clk)
    await FallingEdge(dut.clk)
    dut.rst.value = 0
    trace = []

    async def sampler():
        while True:
            await FallingEdge(dut.clk)
            await ReadOnly()
            trace.append({n: _val(getattr(dut, n)) for n in OUTS + INS})

    async def backpressure(rng):
        while True:
            await FallingEdge(dut.clk)
            dut.s_bready.value = int(rng.random() < 0.6)
            dut.s_rready.value = int(rng.random() < 0.6)

    cocotb.start_soon(sampler())
    bp = cocotb.start_soon(backpressure(random.Random(seed + 1000)))
    return trace, bp


async def _handshake(dut, valid, ready, fields, delay):
    for _ in range(delay):
        await FallingEdge(dut.clk)
    await FallingEdge(dut.clk)
    for n, v in fields:
        getattr(dut, n).value = v
    getattr(dut, valid).value = 1
    for _ in range(200):
        await RisingEdge(dut.clk)
        await ReadOnly()
        if int(getattr(dut, ready).value):
            break
    else:
        assert False, f"{ready} never rose"
    await RisingEdge(dut.clk)
    await FallingEdge(dut.clk)
    getattr(dut, valid).value = 0


async def _traffic(dut, seed, n):
    trace, bp = await _start(dut, seed)
    rng = random.Random(seed)
    nw = nr = 0
    for _ in range(n):
        if rng.random() < 0.6:
            addr = rng.choice((0x0, 0x4, 0x8, 0xC, 0x3))
            data = rng.getrandbits(32) & (0xFFFFFFFE if addr == 0x0 else 0xFFFFFFFF)
            a = cocotb.start_soon(_handshake(dut, "s_awvalid", "s_awready", [("s_awaddr", addr)], rng.randint(0, 3)))
            w = cocotb.start_soon(_handshake(dut, "s_wvalid", "s_wready", [("s_wdata", data)], rng.randint(0, 3)))
            await a
            await w
            nw += 1
        else:
            addr = rng.choice((0x0, 0x4, 0x8, 0xC, 0x3))
            await _handshake(dut, "s_arvalid", "s_arready", [("s_araddr", addr)], rng.randint(0, 3))
            nr += 1
    bp.cancel()
    await FallingEdge(dut.clk)
    dut.s_bready.value = 1
    dut.s_rready.value = 1
    for _ in range(20):
        await RisingEdge(dut.clk)
    await FallingEdge(dut.clk)
    await ReadOnly()
    bad = check_trace(trace)
    sb, n_w, n_ar, n_r = scoreboard(trace)
    b_hs = sum(1 for s in trace if s["s_bvalid"] and s["s_bready"])
    dut._log.info(f"seed {seed}: {len(trace)} cycles, {nw} writes, {nr} reads issued; accepted {n_w} writes, "
                  f"{n_ar} AR; {b_hs} B and {n_r} R handshakes; {len(bad)} protocol and {len(sb)} scoreboard faults")
    assert not bad, bad[:5]
    assert not sb, sb
    assert (n_w, b_hs, n_ar, n_r) == (nw, nw, nr, nr), (n_w, b_hs, n_ar, n_r, nw, nr)


@cocotb.test()
async def test_random_traffic_seed1(dut):
    await _traffic(dut, 1, 300)


@cocotb.test()
async def test_random_traffic_seed2(dut):
    await _traffic(dut, 2, 300)


@cocotb.test()
async def test_random_traffic_seed3(dut):
    await _traffic(dut, 3, 300)


@cocotb.test()
async def test_monitor_catches_violations(dut):
    """Planted faults in synthetic traces; each must be reported."""
    base = {n: 0 for n in OUTS + INS}

    def tr(*rows):
        return [dict(base, **r) for r in rows]
    cases = {
        "B dropped before BREADY": tr({}, {"s_awvalid": 1, "s_awready": 1, "s_wvalid": 1, "s_wready": 1}, {"s_bvalid": 1}, {}),
        "R data changed before RREADY": tr({"s_arvalid": 1, "s_arready": 1}, {"s_rvalid": 1, "s_rdata": 3}, {"s_rvalid": 1, "s_rdata": 5}),
        "B with no write": tr({}, {"s_bvalid": 1, "s_bready": 1}),
        "R with no AR": tr({}, {"s_rvalid": 1, "s_rready": 1}),
        "X on an output": tr({"s_rvalid": None}),
    }
    for name, t in cases.items():
        assert check_trace(t), f"monitor missed: {name}"
    clean = tr({}, {"s_awvalid": 1, "s_awready": 1, "s_wvalid": 1, "s_wready": 1}, {"s_bvalid": 1}, {"s_bvalid": 1, "s_bready": 1}, {})
    assert not check_trace(clean), check_trace(clean)
    dut._log.info(f"{len(cases)} planted faults reported, clean trace passes")
