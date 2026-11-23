"""Directed host-interface tests, second set: weight streams that are short, long or paused,
pixel writes during inference, saturating and boundary pixel values, small FC2 margins and reset
during the pixel load. Each test states its expected outcome. Helpers come from test_directed."""
import os
import sys
import cocotb
from cocotb.triggers import RisingEdge
import numpy as np

sys.path.insert(0, os.environ.get("TB_TOP_DIR", os.path.dirname(os.path.abspath(__file__))))
from test_real_mnist import axi_write, axi_read, reset_dut
from test_real_mnist import AXI_CTRL, AXI_STATUS, AXI_RESULT, AXI_ADDR
from common.mnist_input import quantize_pixel, load_mnist
import full_golden_model as golden
from test_directed import WORDS, NORMAL_CLOCKS, golden_digit, setup, load_pixels, stop, show


async def send_words(dut, words, log, pause_at=None, pause_clocks=0, hook_at=None, hook=None,
                     limit=2000000, extra_limit=20000):
    """Writes words to 0x4 in order. A word not accepted within its limit ends the stream
    (extra_limit applies past the 3,586 real words). log["accepted"] counts accepted words."""
    log["accepted"] = 0
    for n, w in enumerate(words):
        if hook_at is not None and n == hook_at:
            await hook()
        if pause_at is not None and n == pause_at:
            for _ in range(pause_clocks):
                await RisingEdge(dut.clk)
        await RisingEdge(dut.clk)
        dut.s_awaddr.value = 0x4
        dut.s_awvalid.value = 1
        dut.s_wdata.value = w
        dut.s_wvalid.value = 1
        dut.s_bready.value = 1
        ok = False
        for _ in range(limit if n < len(WORDS) else extra_limit):
            await RisingEdge(dut.clk)
            if dut.s_awready.value == 1 and dut.s_wready.value == 1:
                ok = True
                break
        await RisingEdge(dut.clk)
        dut.s_awvalid.value = 0
        dut.s_wvalid.value = 0
        if not ok:
            break
        log["accepted"] += 1


async def run2(dut, c, pixels, words=WORDS, limit=NORMAL_CLOCKS * 2, **kw):
    await load_pixels(dut, pixels)
    await axi_write(dut, AXI_CTRL, 1)
    t0 = c.n
    r = dict(finished=False, digit=None, busy_seen=False)
    task = cocotb.start_soon(send_words(dut, words, r, **kw))
    while c.n - t0 < limit:
        s = await axi_read(dut, AXI_STATUS)
        if s & 2:
            r["busy_seen"] = True
        if r["busy_seen"] and not (s & 2):
            r["finished"] = True
            break
    r["clocks"] = c.n - t0
    r["state_end"] = int(dut.u_fsm.state.value)
    r["w_loaded_end"] = int(dut.w_loaded.value)
    if r["finished"]:
        r["digit"] = (await axi_read(dut, AXI_RESULT)) & 0xF
    r["task"] = task
    return r


@cocotb.test()
async def test_directed2_short_stream(dut):
    """3,000 of 3,586 words, then nothing. Expected: no finish within 2x the normal clocks,
    w_loaded = 4 x accepted words; after reset a full image gives the golden digit."""
    c, imgs, labels = await setup(dut)
    r = await run2(dut, c, imgs[0], words=WORDS[:3000])
    stop(r["task"])
    show("short_stream", r)
    assert not r["finished"] and r["w_loaded_end"] == 4 * r["accepted"], r
    await reset_dut(dut)
    r2 = await run2(dut, c, imgs[1])
    stop(r2["task"])
    show("short_stream_after_reset", r2)
    assert r2["finished"] and r2["digit"] == golden_digit(imgs[1]), r2


@cocotb.test()
async def test_directed2_long_stream(dut):
    """3,586 words plus 1 extra. Expected: golden digit; the extra word is not accepted within
    20,000 clocks while w_loaded is 14,344, so accepted = 3,586."""
    c, imgs, labels = await setup(dut)
    r = await run2(dut, c, imgs[0], words=WORDS + [0])
    await r["task"]
    show("long_stream", r)
    assert r["finished"] and r["digit"] == golden_digit(imgs[0]) and r["accepted"] == len(WORDS), r


@cocotb.test()
async def test_directed2_stuck_host(dut):
    """Weight stream paused 200,000 clocks before word 1,000. Expected: golden digit; clocks logged."""
    c, imgs, labels = await setup(dut)
    r = await run2(dut, c, imgs[0], limit=NORMAL_CLOCKS * 3, pause_at=1000, pause_clocks=200000)
    stop(r["task"])
    show("stuck_host", r)
    assert r["finished"] and r["digit"] == golden_digit(imgs[0]), r


@cocotb.test()
async def test_directed2_writes_during_inference(dut):
    """Before weight word 100 (busy), write pixel address 0 and pixel data 0x7F. Expected: the run
    finishes; whether the digit still equals the golden digit of the unmodified image is logged."""
    c, imgs, labels = await setup(dut)

    async def hook():
        await axi_write(dut, AXI_ADDR, 0)
        await axi_write(dut, AXI_RESULT, 0x7F)
    r = await run2(dut, c, imgs[0], hook_at=100, hook=hook)
    stop(r["task"])
    r["golden_unmodified"] = golden_digit(imgs[0])
    show("writes_during_inference", r)
    assert r["finished"], r


@cocotb.test()
async def test_directed2_saturation(dut):
    """All-255 image, then all-0 image, reset between. Expected: each digit equals the golden digit."""
    c, imgs, labels = await setup(dut)
    for tag, v in (("all_255", 255), ("all_0", 0)):
        px = np.full(784, v, dtype=np.int64)
        r = await run2(dut, c, px)
        stop(r["task"])
        r["golden"] = golden_digit(px)
        show("saturation_" + tag, r)
        assert r["finished"] and r["digit"] == r["golden"], r
        await reset_dut(dut)


@cocotb.test()
async def test_directed2_boundary_pixels(dut):
    """Pixels cycling 0, 1, 127, 128, 254, 255. Expected: golden digit."""
    c, imgs, labels = await setup(dut)
    px = np.array([(0, 1, 127, 128, 254, 255)[i % 6] for i in range(784)], dtype=np.int64)
    r = await run2(dut, c, px)
    stop(r["task"])
    r["golden"] = golden_digit(px)
    show("boundary_pixels", r)
    assert r["finished"] and r["digit"] == r["golden"], r


@cocotb.test()
async def test_directed2_small_margin(dut):
    """The 3 images with the smallest FC2 top-two margin among the first 300 test images.
    Expected: each digit equals the golden digit."""
    c, imgs, labels = await setup(dut)
    many, _ = load_mnist(300)
    p = golden.load_params()
    m = []
    for i, im in enumerate(many):
        sp = [q - 256 if q > 127 else q for q in (quantize_pixel(int(b)) for b in im)]
        d, layers = golden.predict(np.array(sp, dtype=np.int64), p)
        top = sorted((int(x) for x in layers["fc2"]), reverse=True)
        m.append((top[0] - top[1], i))
    m.sort()
    for margin, i in m[:3]:
        r = await run2(dut, c, many[i])
        stop(r["task"])
        r["image"] = i
        r["margin"] = margin
        r["golden"] = golden_digit(many[i])
        show("small_margin", r)
        assert r["finished"] and r["digit"] == r["golden"], r
        await reset_dut(dut)


@cocotb.test()
async def test_directed2_reset_during_load(dut):
    """Reset after 200 of 784 pixel writes, then a full image. Expected: golden digit."""
    c, imgs, labels = await setup(dut)
    for i in range(200):
        await axi_write(dut, AXI_ADDR, i)
        await axi_write(dut, AXI_RESULT, quantize_pixel(int(imgs[0][i])))
    await reset_dut(dut)
    r = await run2(dut, c, imgs[1])
    stop(r["task"])
    show("reset_during_load", r)
    assert r["finished"] and r["digit"] == golden_digit(imgs[1]), r
