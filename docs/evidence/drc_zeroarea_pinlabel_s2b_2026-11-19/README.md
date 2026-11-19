# Zero-area and pin-label checks of the s2b GDS

Two small PDK decks from libs.tech/klayout/drc, run with KLayout 0.29.8 on the Magic stream-out 13-magic-streamout/mnist_cnn_top.gds (sha256 1fcb24d6a591cd39) of s2b.

zeroarea.rb.drc looks for shapes with zero area and paths with zero length. Its log reports 0 zero-area shapes, 0 zero-length paths and 0 zero-area objects in total (zeroarea_log.txt), and zeroarea.xml has 0 items.

pin_label_purposes_overlapping_drawing.rb.drc flags any pin or label shape that is not over the drawing purpose of the same layer, for each layer it lists from nwell up. pwell is skipped by default. The deck writes a category only when a check finds shapes, so an empty report means every pin and label shape sits on drawn geometry. pinlabel.xml is the deep-mode run with 2 threads and has 0 items. The deck notes that deep mode was not verified for a pin and its drawing on different hierarchy levels, so it was run again with flat_mode=true, and pinlabel_flat.xml has 0 items as well.

klayout -b -r zeroarea.rb.drc -rd input=<gds> -rd top_cell_name=mnist_cnn_top -rd report=zeroarea.xml

klayout -b -r pin_label_purposes_overlapping_drawing.rb.drc -rd input=<gds> -rd top_cell_name=mnist_cnn_top -rd report=pinlabel.xml -rd threads=2

The flat run adds -rd flat_mode=true and writes pinlabel_flat.xml.
