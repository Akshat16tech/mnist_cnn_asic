# Metal density of the s2b GDS

The PDK deck libs.tech/klayout/drc/met_min_ca_density.lydrc run with KLayout 0.29.8 on the Magic stream-out 13-magic-streamout/mnist_cnn_top.gds (sha256 1fcb24d6a591cd39) of s2b:

klayout -b -r met_min_ca_density.lydrc -rd input=<gds> -rd top_cell=mnist_cnn_top -rd report=density.xml

For each layer the deck computes the clear area, 1 minus the drawn and fill area over the chip boundary (layer 235/4), and flags the layer if the clear area is below 0.4, that is metal density above 0.6. It has no minimum density rule.

| Layer | Clear area | Metal density |
|---|---|---|
| li1 | 0.7369 | 26.31 % |
| met1 | 0.8282 | 17.18 % |
| met2 | 0.8912 | 10.88 % |
| met3 | 0.9631 | 3.69 % |
| met4 | 0.9251 | 7.49 % |
| met5 | 0.8541 | 14.59 % |

density.xml has 0 items. density_log.txt has the deck's log lines. The layout has no metal fill, so a minimum density rule, if one applies at chip level, is not checked here.
