# Bar chart of worst setup and hold slack per path group and corner from path_groups_s2b_2026-11-18/table.txt.
import sys
import matplotlib; matplotlib.use('Agg'); import matplotlib.pyplot as plt
src,out=sys.argv[1],sys.argv[2]; sec=None; data={'setup':{},'hold':{}}; corners=None
for l in open(src):
    if l.startswith('setup:') or l.startswith('hold:'):
        sec=l.split(':')[0]; corners=l.split('corners')[1].split(); continue
    p=l.split()
    if sec and len(p)==len(corners)+1: data[sec][p[0]]=[float(x.split('/')[0]) if x.split('/')[0] not in ('-','') else None for x in p[1:]]
fig,ax=plt.subplots(2,1,figsize=(12,8))
for a,sec in zip(ax,['setup','hold']):
    groups=[g for g in data[sec] if g!='all' and any(v is not None for v in data[sec][g])]; w=0.8/max(1,len(groups))
    for i,g in enumerate(groups):
        xs=[j+i*w for j,v in enumerate(data[sec][g]) if v is not None]; ys=[v for v in data[sec][g] if v is not None]
        a.bar(xs,ys,w,label=g)
    a.set_xticks([j+0.4 for j in range(len(corners))]); a.set_xticklabels(corners,rotation=30,fontsize=8)
    a.set_ylabel(sec+' worst slack (ns)'); a.set_ylim(0,a.get_ylim()[1]*1.2); a.legend(fontsize=7,ncol=4); a.axhline(0,color='k',lw=0.5)
fig.tight_layout(); fig.savefig(out,dpi=120); print('wrote',out)
