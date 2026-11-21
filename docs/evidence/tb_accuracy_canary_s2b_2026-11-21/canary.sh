# canary rerun on the RTL of record: same fault, same 3 images, Verilator; scratch only
set -u
O=$HOME/s_canary_2026-11-21; M=$HOME/mnist_cnn_asic; E=$M/docs/evidence/tb_accuracy_canary_2026-10-03
cd "$M"
echo "start $(date) head $(git log -1 --format=%h) rtl_last $(git log -1 --format=%h -- rtl)"
python3 "$E/select_fault.py" weights/hex/weights_all.hex "$O" 3 > "$O/select.log" 2>&1; echo "select rc=$?"
if cmp -s "$O/expected.txt" "$E/expected.txt"; then echo "expected same: $(cat $O/expected.txt)"; else echo "expected DIFFERS"; fi
echo "canary hex $(sha256sum $O/weights_all_canary.hex | cut -c1-16)"; cat "$E/hex.sha256"
cp "$E/canary_wsel.py" "$O/"
cd tb/test_top
PYTHONDONTWRITEBYTECODE=1 PYTHONPATH="$O:${PYTHONPATH:-}" CANARY_WEIGHT_HEX="$O/weights_all_canary.hex" N_IMAGES=3 COCOTB_TEST_FILTER=test_real_mnist_images SIM_BUILD="$O/sim_build" COCOTB_RESULTS_FILE="$O/results.xml" timeout 3600 make MODULE=canary_wsel,test_real_mnist > "$O/run.log" 2>&1
echo "make rc=$? (2 expected: the test must fail)"
grep -E 'disagrees|agree|TESTS=' "$O/run.log" | tr -s ' ' | cut -c1-200
echo "tree dirty after: $(cd $M && git status --porcelain | wc -l)"; echo "end $(date)"
