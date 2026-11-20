# magic_macro_mode_2026-09-27

This folder had no README. The lines below are what the repo already records about it.

## Where the docs cite it

- docs/DECISIONS.md line 897: MAGIC_MACRO_STD_CELL_SOURCE changes from macro to PDK. In macro mode Magic placed the two FN weight banks 455.3 um right of their DEF position, past the die edge, while KLayout matched the DEF, which gave 9,294,475 XOR d
- docs/DECISIONS.md line 901: Run so_6345dd7 used PDK mode. Its KLayout XOR found 16,146,282 differences, all inside the 11 SRAM macros (cp1m and cfom mask layers, licon1, labels, pins, boundary, via): PDK mode redraws the SRAM interiors from Magic's

## Files

- summary.txt (1053 bytes)
