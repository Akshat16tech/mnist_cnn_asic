read_db /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb
proc shot {name} { if {[catch {save_image -width 6000 $::O/$name.png} e]} { puts "FAIL $name: $e" } else { puts "OK $name" } }
set ::O /mnt/e/MNIST_CNN_ASIC/MNIST_CNN_ASIC_GDSII_build/openroad
gui::set_display_controls "Nets/*" visible false
gui::set_display_controls "Nets/Clock" visible true
gui::set_display_controls "Instances/StdCells/*" visible false
shot clock_nets
gui::set_display_controls "Nets/Clock" visible false
gui::set_display_controls "Nets/Power" visible true
gui::set_display_controls "Nets/Ground" visible true
shot power_grid
gui::set_display_controls "Nets/*" visible false
gui::set_display_controls "Instances/StdCells/*" visible true
shot placement_cells
gui::set_display_controls "Heat Maps/Placement Density" visible true
shot placement_density
gui::set_display_controls "Heat Maps/Placement Density" visible false
gui::set_display_controls "Nets/*" visible true
gui::zoom_to 950 1900 1150 2058.56
shot zoom_top_pins
exit
