# Source the actual magicrc so tech search path AND gds/cif output style get configured.
# This is the step that was missing before - tech load alone is not sufficient.
source /home/ak_4682/.volare/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.tech/magic/sky130A.magicrc

set outdir "/home/ak_4682/mnist_cnn_asic/pnr/openlane/macro_gds"

# Pin pitch and clearance must match gen_macro_lef.py exactly, or the LEF and GDS
# will disagree on pin location, which is its own class of LVS/PnR bug.
set pin_pitch 2.72
set clearance 0.28

proc paint_rect {llx lly urx ury} {
    box ${llx}um ${lly}um ${urx}um ${ury}um
    paint met1
}

proc make_macro_gds {name port_list width outdir pin_pitch clearance} {
    set num_pins [llength $port_list]
    set height [expr {max(300.0, $num_pins * $pin_pitch + 20)}]

    load $name -quiet
    tech load sky130A

    # VSS rail - full width strip at bottom, isolated on its own
    paint_rect 0.0 0.0 $width 4.00

    # VDD rail - full width strip at top, isolated on its own
    paint_rect 0.0 [expr {$height - 4.0}] $width $height

    # Each signal pin painted as its OWN small isolated rectangle.
    # Nothing touches the rails (clearance gap) and nothing touches its neighbors
    # (pin_pitch minus pin height leaves real gap between each pin).
    set y [expr {4.00 + $clearance}]
    foreach pin $port_list {
        paint_rect 0.0 $y 0.32 [expr {$y + 0.32}]
        set y [expr {$y + $pin_pitch}]
    }

    property FIXED_BBOX "0 0 [expr {int($width*1000)}] [expr {int($height*1000)}]"
    save $name

    set gdsfile "$outdir/$name.gds"
    gds write $gdsfile

    # Actually verify the write succeeded instead of blindly printing success.
    if {[file exists $gdsfile] && [file size $gdsfile] > 0} {
        puts "VERIFIED OK: wrote $gdsfile, size [file size $gdsfile] bytes, $num_pins pins, isolated geometry"
    } else {
        puts "*** WRITE FAILURE: $gdsfile is missing or zero bytes - DO NOT TRUST THIS MACRO ***"
    }
}

# Port lists must match gen_macro_lef.py exactly (name count, not necessarily widths here
# since we only need pin COUNT for vertical placement, actual per-bit names are in the LEF)
make_macro_gds feature_buffer [lrepeat 48 x] 300.0 $outdir $pin_pitch $clearance
make_macro_gds image_buffer   [lrepeat 40 x] 300.0 $outdir $pin_pitch $clearance
make_macro_gds weight_rom     [lrepeat 25 x] 300.0 $outdir $pin_pitch $clearance

puts "Done. Check for any *** WRITE FAILURE *** lines above before trusting these macros."
exit
