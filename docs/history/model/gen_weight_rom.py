import numpy as np
import os

_REPO = os.path.abspath(os.path.join(os.path.dirname(__file__), ".."))
HEX_PATH = os.path.join(_REPO, "weights", "hex", "weights_all.hex")
OUT_V    = os.path.join(_REPO, "rtl", "memory", "weight_rom.v")

# Read hex file
weights = []
with open(HEX_PATH) as f:
    for line in f:
        line = line.strip()
        if line:
            val = int(line, 16)
            if val > 127:
                val -= 256  # convert to signed
            weights.append(val)

depth = len(weights)
print(f"Loaded {depth} weights")

with open(OUT_V, 'w') as f:
    f.write("module weight_rom (\n")
    f.write("    input  wire        clk,\n")
    f.write("    input  wire [15:0] addr,\n")
    f.write("    output reg  signed [7:0] data_out\n")
    f.write(");\n\n")
    f.write("always @(posedge clk) begin\n")
    f.write("    case (addr)\n")
    for i, w in enumerate(weights):
        f.write(f"        16'd{i}: data_out <= 8'sd{w};\n")
    f.write(f"        default: data_out <= 8'sd0;\n")
    f.write("    endcase\n")
    f.write("end\n\n")
    f.write("endmodule\n")

print(f"Generated {OUT_V}")
print(f"ROM depth: {depth} entries")
