# Draft report: GRT_ADJUSTMENT never reaches the metal layers when the PDK sets GRT_LAYER_ADJUSTMENTS

Status: draft, not filed, not yet checked against existing OpenLane 2 issues. Seen with OpenLane 2.3.10 and sky130A.

## Summary

`set_layer_adjustments.tcl` applies `GRT_ADJUSTMENT` to every layer, then overwrites each routing layer, in order from li1, with the matching entry of `GRT_LAYER_ADJUSTMENTS`, and does not skip zero entries. The sky130A list is 0.99, 0, 0, 0, 0, 0. So with any `GRT_ADJUSTMENT`, li1 gets 0.99 and met1 to met5 get 0: global routing assumes full track capacity on every metal, and the user's setting has no effect on the metals.

## Evidence

On one design every run had met1 to met5 at 0 adjustment, including a run with `GRT_ADJUSTMENT` 0.3 that was meant to test derating. Setting `GRT_LAYER_ADJUSTMENTS` to 0.99, 0.3, 0.3, 0.3, 0.3, 0.3 is what changed the metal capacity.

## Suggested fix

Either skip zero entries of `GRT_LAYER_ADJUSTMENTS` so `GRT_ADJUSTMENT` stays in effect, or log a warning when `GRT_ADJUSTMENT` is set and a per-layer list overrides it. Documenting the precedence next to both variables would also have been enough to catch it.
