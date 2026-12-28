# Reruns of the gate-level simulation checks, s2b

The SRAM setup and hold checks fire in simulation: the run sram1fault reports 48,124 violations. The digit still matches in that run, so a pass needs a match and 0 violations (summary.txt).

result.csv has 15 runs of OSS-CVC 7.00b on the final netlist at 15.5 ns, started on 20 December 2026, with the log hash and the result of each. The subfolders hold logs and input hashes. The rows on reset are explained under W-GLS-RST and W-RSTSYNC in docs/WAIVERS.md, and halfmon and edgemon are the source of figure S74. The est rows were made before 483523b, when the SRAM model ignored the read delay of the SDF, so they do not test SRAM read timing.
