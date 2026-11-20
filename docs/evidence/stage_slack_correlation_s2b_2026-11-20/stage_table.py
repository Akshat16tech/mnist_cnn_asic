# Worst setup and hold per STA step of the s2b flow at the tt corner, from each step's own reports.
import os,re,sys
R='pnr/openlane/runs/p119_final_t1550'; S='pnr/openlane/runs/p119_final_t1550_s2b'
steps=[('global placement, before repair',R+'/30-openroad-stamidpnr'),('after CTS',R+'/35-openroad-stamidpnr-1'),
 ('after CTS resizer (hold repair)',R+'/37-openroad-stamidpnr-2'),('after GRT resizer',R+'/44-openroad-stamidpnr-3'),
 ('post-route, before ECO',R+'/56-openroad-stapostpnr/nom_tt_025C_1v80'),('s2b signoff (ECO)',S+'/11-openroad-stapostpnr/nom_tt_025C_1v80')]
def worst(f):
    t=open(f).read(); sp=re.search(r'Startpoint: (\S+)',t); ep=re.search(r'Endpoint: (\S+)',t); sl=re.search(r'(-?\d+\.\d+)\s+slack',t)
    return (float(sl.group(1)) if sl else None, sp.group(1) if sp else '-', ep.group(1) if ep else '-')
print('stage | step | setup ws | setup start -> end | hold ws | hold start -> end')
for name,d in steps:
    s=worst(d+'/max.rpt'); h=worst(d+'/min.rpt')
    print(f'{name} | {os.path.relpath(d,"pnr/openlane/runs")} | {s[0]:+.4f} | {s[1]} -> {s[2]} | {h[0]:+.4f} | {h[1]} -> {h[2]}')
