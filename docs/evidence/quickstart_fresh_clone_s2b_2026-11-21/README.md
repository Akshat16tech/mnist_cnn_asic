# Quick start from a fresh clone (2026-11-21)

Question: does a fresh clone of the branch, with nothing taken from an existing checkout, fetch its test data and pass the quick start?

Method (run.log): git clone over file:// of the branch head, so the clone holds only tracked files; tb/test_top/data is ignored (.gitignore, data/), so the clone starts with no MNIST files. Then, inside the clone: bash scripts/get_mnist.sh (downloads the t10k images and labels and checks the four sha256 values of the CI workflow), then bash scripts/quickstart.sh WORKDIR with the one-image step on.

Result (run.log): the clone head is 3c6d3d0, MNIST files present before the fetch 0, four sha256 checks OK, quickstart: env, lint, axi_formal, axi_protocol and one_image all PASS. one_image_summary.txt holds the image lines; the clone's tree is clean afterwards.
