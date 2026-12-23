# Setup at 1.60 V and 1.40 V

OpenSTA in OpenROAD on the final ODB of p119_final_t1550_s2b with the max SPEF and syn/constraints_t1550.sdc, once with the ss_100C_1v60 standard-cell library and once with ss_100C_1v40.

| Library | Worst setup, ns | TNS, ns | Worst path |
|---|---|---|---|
| ss_100C_1v60 | +0.7534 | 0.0000 | _29279_ to _29726_ |
| ss_100C_1v40 | -5.2999 | -224.6143 | _29279_ to _29723_ |

The 1.60 V run is the control: it repeats the signoff value.

Limits: the SRAM library is the 1.60 V SS estimate in both runs, because no 1.40 V one exists. Hold was not run. The straight line between the two points is not a model of the cells: delay is expected to rise faster as the supply falls, and then the slack just below 1.60 V is better than the line. No run between the two voltages checks that.
