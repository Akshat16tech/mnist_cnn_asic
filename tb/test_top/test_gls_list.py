# Gate-level (or RTL) run over an explicit list of MNIST indices.
# Env: IMG_LIST (comma-separated indices), SHARD_RESULTS (append-only CSV: idx,rtl,label,py,sim_ns,wall_s).
# Indices already in SHARD_RESULTS are skipped, so a killed run resumes where it stopped.
import os
import time
import numpy as np
import cocotb
from cocotb.clock import Clock
from cocotb.utils import get_sim_time
from test_real_mnist import run_real_inference, reset_dut, load_mnist, quantize_pixel, golden

LIST = [int(x) for x in os.environ["IMG_LIST"].split(",") if x.strip()]
OUT = os.environ["SHARD_RESULTS"]


def done_indices():
    done = set()
    if os.path.exists(OUT):
        for line in open(OUT):
            f = line.strip().split(",")
            if len(f) == 6 and f[0].isdigit():
                done.add(int(f[0]))
    return done


@cocotb.test()
async def test_gls_list(dut):
    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())
    await reset_dut(dut)
    done = done_indices()
    todo = [i for i in LIST if i not in done]
    imgs, labels = load_mnist(max(LIST) + 1)
    params = golden.load_params()
    cocotb.log.info(f"LIST n={len(LIST)} already_done={len(done & set(LIST))} todo={len(todo)} first={todo[:3]}")
    for idx in todo:
        t0 = time.time()
        s0 = get_sim_time("ns")
        rtl = await run_real_inference(dut, imgs[idx], idx)
        sp = [q - 256 if q > 127 else q for q in (quantize_pixel(int(b)) for b in imgs[idx])]
        py, _ = golden.predict(np.array(sp, dtype=np.int64), params)
        line = f"{idx},{rtl},{int(labels[idx])},{py},{get_sim_time('ns') - s0:.0f},{time.time() - t0:.1f}"
        with open(OUT, "a") as f:
            f.write(line + "\n")
            f.flush()
            os.fsync(f.fileno())
        cocotb.log.info(f"SHARD_RESULT {line}")
        await reset_dut(dut)
    cocotb.log.info(f"LIST_DONE n={len(LIST)} lines_in_file={len(done_indices() & set(LIST))}")
    want = set(LIST)
    rows = {}
    for line in open(OUT):
        f = line.strip().split(",")
        if len(f) == 6 and f[0].isdigit() and int(f[0]) in want:
            rows[int(f[0])] = f
    missing = sorted(want - set(rows))
    assert not missing, f"no result for images {missing}"
    bad = sorted(i for i, f in rows.items() if f[1] != f[3])
    assert not bad, f"chip digit differs from golden on images {bad}"
