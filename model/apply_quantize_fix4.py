path = 'quantize.py'
with open(path) as f:
    content = f.read()

old = "def calibrate_scales(W, B, weight_scales, calib_loader):"
new = "FIXED_INPUT_SCALE = 0.02221643  # matches RTL's fixed conv1 input scale\n\ndef calibrate_scales(W, B, weight_scales, calib_loader):"

count = content.count(old)
assert count == 1, f"expected 1 match, found {count}"
content = content.replace(old, new, 1)

with open(path, 'w') as f:
    f.write(content)

print("FIXED_INPUT_SCALE definition added.")
