import sys

def expand_pins(port_list):
    pins = []
    for name, width, direction in port_list:
        if width == 1:
            pins.append((name, direction))
        else:
            for i in range(width):
                pins.append((f"{name}[{i}]", direction))
    return pins

def write_lef(macro_name, port_list, out_path):
    pins = expand_pins(port_list)
    pin_pitch = 2.72
    CLEARANCE = 0.28
    height = max(300.0, len(pins) * pin_pitch + 20)
    width = 300.0

    lines = []
    lines.append(f"MACRO {macro_name}")
    lines.append("  CLASS BLOCK ;")
    lines.append("  ORIGIN 0.0 0.0 ;")
    lines.append(f"  FOREIGN {macro_name} 0.0 0.0 ;")
    lines.append(f"  SIZE {width} BY {height:.2f} ;")
    lines.append("  SYMMETRY X Y ;")

    lines.append("  PIN VDD")
    lines.append("    DIRECTION INOUT ;")
    lines.append("    USE POWER ;")
    lines.append("    PORT")
    lines.append("      LAYER met1 ;")
    lines.append(f"        RECT 0.0 {height-4.0:.2f} {width} {height:.2f} ;")
    lines.append("    END")
    lines.append("  END VDD")

    lines.append("  PIN VSS")
    lines.append("    DIRECTION INOUT ;")
    lines.append("    USE GROUND ;")
    lines.append("    PORT")
    lines.append("      LAYER met1 ;")
    lines.append(f"        RECT 0.0 0.0 {width} 4.00 ;")
    lines.append("    END")
    lines.append("  END VSS")

    y = 4.00 + CLEARANCE
    for pin_name, direction in pins:
        d = "INPUT" if direction == "input" else "OUTPUT"
        lines.append(f"  PIN {pin_name}")
        lines.append(f"    DIRECTION {d} ;")
        lines.append("    USE SIGNAL ;")
        lines.append("    PORT")
        lines.append("      LAYER met1 ;")
        lines.append(f"        RECT 0.0 {y:.2f} 0.32 {y+0.32:.2f} ;")
        lines.append("    END")
        lines.append(f"  END {pin_name}")
        y += pin_pitch

    if y + 0.32 > height - 4.0 - CLEARANCE:
        print(f"WARNING {macro_name}: top pin may crowd VDD rail", file=sys.stderr)

    lines.append(f"END {macro_name}")

    with open(out_path, "w") as f:
        f.write("\n".join(lines) + "\n")
    print(f"Wrote {out_path}: {len(pins)} signal pins + VDD/VSS, size {width} x {height:.2f}")

feature_buffer_ports = [
    ("clk", 1, "input"), ("rst", 1, "input"), ("wr_en", 1, "input"),
    ("wr_bank_sel", 1, "input"), ("wr_addr", 13, "input"), ("wr_data", 8, "input"),
    ("rd_en", 1, "input"), ("rd_bank_sel", 1, "input"), ("rd_addr", 13, "input"),
    ("rd_data", 8, "output"),
]

image_buffer_ports = [
    ("clk", 1, "input"), ("rst", 1, "input"), ("wr_en", 1, "input"),
    ("rd_en", 1, "input"), ("wr_addr", 10, "input"), ("rd_addr", 10, "input"),
    ("wr_data", 8, "input"), ("rd_data", 8, "output"),
]

weight_rom_ports = [
    ("clk", 1, "input"), ("addr", 16, "input"), ("data_out", 8, "output"),
]

write_lef("feature_buffer", feature_buffer_ports, sys.argv[1] + "/feature_buffer.lef")
write_lef("image_buffer", image_buffer_ports, sys.argv[1] + "/image_buffer.lef")
write_lef("weight_rom", weight_rom_ports, sys.argv[1] + "/weight_rom.lef")
