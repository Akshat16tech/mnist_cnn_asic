# Macro GDS abstracts for macro_views_v2 LEFs.
# Dimensions MUST match gen_macro_lef.py exactly or LEF/GDS disagree.
source /home/ak_4682/.volare/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.tech/magic/sky130A.magicrc
set outdir "/home/ak_4682/mnist_cnn_asic/pnr/openlane/macro_gds_v2"
file mkdir $outdir
set pin_pitch 2.72
set clearance 0.28

proc paint_rect {llx lly urx ury} {
    box ${llx}um ${lly}um ${urx}um ${ury}um
    paint met1
}

proc make_macro_gds {name num_pins size outdir pin_pitch clearance} {
    set width $size
    set height $size
    set pin_extent [expr {4.0 + $clearance + $num_pins * $pin_pitch}]
    if {$pin_extent > [expr {$height - 4.0}]} {
        puts "*** ERROR: $name pins need ${pin_extent}um but height is ${height}um ***"
        return
    }
    load $name -quiet
    tech load sky130A
    paint_rect 0.0 0.0 $width 4.00
    paint_rect 0.0 [expr {$height - 4.0}] $width $height
    set y [expr {4.00 + $clearance}]
    for {set i 0} {$i < $num_pins} {incr i} {
        paint_rect 0.0 $y 0.32 [expr {$y + 0.32}]
        set y [expr {$y + $pin_pitch}]
    }
    property FIXED_BBOX "0 0 [expr {int($width*1000)}] [expr {int($height*1000)}]"
    save $name
    set gdsfile "$outdir/$name.gds"
    gds write $gdsfile
    if {[file exists $gdsfile] && [file size $gdsfile] > 0} {
        puts "VERIFIED OK: $name ${width}x${height}um, $num_pins pins, [file size $gdsfile] bytes"
    } else {
        puts "*** WRITE FAILURE: $gdsfile ***"
    }
}

make_macro_gds feature_buffer 48 580.0 $outdir $pin_pitch $clearance
make_macro_gds weight_rom     25 540.0 $outdir $pin_pitch $clearance
make_macro_gds image_buffer   40 130.0 $outdir $pin_pitch $clearance
puts "Done. Check for *** lines above."
exit
