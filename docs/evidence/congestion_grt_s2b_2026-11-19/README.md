# Global routing congestion of the s2b parent run

s2b continues from pnr/openlane/runs/p119_final_t1550, which ran global routing at step 38. grt_tables.txt has the final congestion report of step 38 and the totals of steps 40 and 43, copied from their logs.

| Layer | Resource | Demand | Usage | Overflow H / V / total |
|---|---|---|---|---|
| met1 | 458000 | 69906 | 15.26 % | 0 / 0 / 0 |
| met2 | 422360 | 80441 | 19.05 % | 0 / 0 / 0 |
| met3 | 293571 | 13390 | 4.56 % | 0 / 0 / 0 |
| met4 | 135657 | 8004 | 5.90 % | 0 / 0 / 0 |
| met5 | 37971 | 406 | 1.07 % | 0 / 0 / 0 |
| Total | 1347559 | 172147 | 12.77 % | 0 / 0 / 0 |

li1 has no routing resource. Global wirelength at step 38 is 1,624,936 um. After the post-GRT repair (step 40) usage is 12.79 % and after the post-GRT resizer (step 43) 12.83 %, both with 0 overflow. met1 and met2 carry 87.3 % of the routing demand.
