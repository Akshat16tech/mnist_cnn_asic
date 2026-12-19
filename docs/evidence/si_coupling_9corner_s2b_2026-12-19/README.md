# Coupling bracket at 9 corners on s2b

Coupling capacitance on s2b was scaled by 0 and by 2, first on data nets only and then on all nets, with STA at 9 corners (table.md).
Worst setup is -0.784 ns at max_ss_100C_1v60 with all nets x2, and -0.622 ns with data nets only.
Worst hold is -0.128 ns at the same corner with all nets x2; with data nets only, hold stays positive.
No aggressor timing windows or delta delay are used, so this is a bound, not an SI result.
The most coupled net is net5704, 0.198 pF, 80.3 % of its capacitance in the max SPEF.
