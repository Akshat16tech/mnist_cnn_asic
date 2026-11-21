# Fetch the MNIST test set (t10k images and labels) and check its sha256.
# Same files, mirrors and hashes as .github/workflows/unit_tests.yml.
# Usage: bash scripts/get_mnist.sh [DIR]
# DIR defaults to tb/test_top/data/MNIST/raw, where common/mnist_input.py looks;
# for another DIR, set MNIST_DATA_DIR=DIR before running the tests.
set -eu
R=$(cd "$(dirname "$0")/.." && pwd)
D=${1:-$R/tb/test_top/data/MNIST/raw}
mkdir -p "$D"
cd "$D"
for f in t10k-images-idx3-ubyte t10k-labels-idx1-ubyte; do
  if [ -s "$f.gz" ]; then echo "have $f.gz"
  else curl -fsSL --retry 3 -o "$f.gz" "https://ossci-datasets.s3.amazonaws.com/mnist/$f.gz" || curl -fsSL --retry 3 -o "$f.gz" "https://storage.googleapis.com/cvdf-datasets/mnist/$f.gz"
  fi
  gunzip -kf "$f.gz"
done
printf '%s\n' \
  "8d422c7b0a1c1c79245a5bcf07fe86e33eeafee792b84584aec276f5a2dbc4e6  t10k-images-idx3-ubyte.gz" \
  "0fa7898d509279e482958e8ce81c8e77db3f2f8254e26661ceb7762c4d494ce7  t10k-images-idx3-ubyte" \
  "f7ae60f92e00ec6debd23a6088c31dbd2371eca3ffa0defaefb259924204aec6  t10k-labels-idx1-ubyte.gz" \
  "ff7bcfd416de33731a308c3f266cc351222c34898ecbeaf847f06e48f7ec33f2  t10k-labels-idx1-ubyte" | sha256sum -c -
echo "MNIST test set checked in $D"
