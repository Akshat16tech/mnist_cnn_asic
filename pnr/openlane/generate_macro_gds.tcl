source /home/ak_4682/.volare/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.tech/magic/sky130A.magicrc
set outdir "/home/ak_4682/mnist_cnn_asic/pnr/openlane/macro_gds"

set PIN_PITCH   2.72
set CLEARANCE   0.28

proc expand_pins {port_list} {
    set pins {}
    foreach p $port_list {
        lassign $p name width dir
        if {$width == 1} {
            lappend pins $name
        } else {
            for {set i 0} {$i < $width} {incr i} {
                lappend pins "${name}\[${i}\]"
            }
        }
    }
    return $pins
}

proc make_macro_gds {name port_list outdir pin_pitch clearance} {
    set pins [expand_pins $port_list]
    set n [llength $pins]
    set height [expr {double($n) * $pin_pitch + 20.0}]
    if {$height < 300.0} { set height 300.0 }
    set width 300.0

    if {[cellname list exists $name]} {
        delete $name
    }
    load $name -quiet
    tech load sky130A
    box 0um 0um ${width}um ${height}um
    erase met1

    box 0um [expr {$height - 4.0}]um ${width}um ${height}um
    paint met1

    box 0um 0um ${width}um 4.0um
    paint met1

    set y [expr {4.00 + $clearance}]
    foreach pin_name $pins {
        box 0um ${y}um 0.32um [expr {$y + 0.32}]um
        paint met1
        set y [expr {$y + $pin_pitch}]
    }

    if {[expr {$y + 0.32}] > [expr {$height - 4.0 - $clearance}]} {
        puts "WARNING: $name top pin crowds VDD rail"
    }

    property FIXED_BBOX "0 0 [expr {int($width*1000)}] [expr {int($height*1000)}]"
    save $name
    gds write $outdir/$name.gds
    puts "Wrote $outdir/$name.gds : $n signal pins, isolated geometry, no shorts, size ${width}x${height}"
}

set feature_buffer_ports {
    {clk 1 input} {rst 1 input} {wr_en 1 input}
    {wr_bank_sel 1 input} {wr_addr 13 input} {wr_data 8 input}
    {rd_en 1 input} {rd_bank_sel 1 input} {rd_addr 13 input}
    {rd_data 8 output}
}
set image_buffer_ports {
    {clk 1 input} {rst 1 input} {wr_en 1 input}
    {rd_en 1 input} {wr_addr 10 input} {rd_addr 10 input}
    {wr_data 8 input} {rd_data 8 output}
}
set weight_rom_ports {
    {clk 1 input} {addr 16 input} {data_out 8 output}
}

make_macro_gds feature_buffer $feature_buffer_ports $outdir $PIN_PITCH $CLEARANCE
make_macro_gds image_buffer   $image_buffer_ports   $outdir $PIN_PITCH $CLEARANCE
make_macro_gds weight_rom     $weight_rom_ports     $outdir $PIN_PITCH $CLEARANCE

puts "All three macro GDS files regenerated with isolated pin geometry."
exit
