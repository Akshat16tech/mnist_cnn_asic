# Slack at the 9 corners before and after the s2b ECO

slack.tsv lists worst slack (ws) and total negative slack (tns) for setup and hold. The values are the timing__setup and timing__hold keys of final/metrics.json of p119_final_t1550 (before, sha256 75c11b57a0c7e82db5a75c875e4a87e5cdae25be7ece16d18af173c0cf1750bf) and p119_final_t1550_s2b (after, sha256 ec12422e34d381c1ffa52c714bf8e87c412064c206c19cef41d43deed7810e55). Both runs used the TT SRAM library at every corner. The run folders are not in git.

Do not take the wire length after the ECO from the same file: it still holds the value of the parent run (docs/WAIVERS.md, W-ECOMET).
