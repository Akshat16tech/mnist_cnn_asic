import re,sys,os
O,NL,LIB=sys.argv[1],sys.argv[2],sys.argv[3]
OUT={'X','Y','Q','Q_N','HI','LO'}
def parse(f):
    d={}; s=0; r=0; prev=None
    for l in open(f):
        t=l.split()
        if l.startswith('max slew'): s=1; continue
        if s and 'VIOLATED' in l:
            if re.match(r'^-?[0-9.]+$',t[0]): p=prev; v=float(t[1])
            else: p=t[0]; v=float(t[2])
            d[p]=max(v,d.get(p,0)); r+=1
        elif s and not l.strip() and r>0: break
        if t: prev=t[0]
    return d
drv=lambda p: 'u_sram/' not in p and p.split('/')[-1] in OUT
A,B='so_ef854d9','so_ef854d9_eco'
print("== 2. flow cross-check (rows at the SDC limit; flow had run10 230/230/230, eco 222/220/220 at max/min/nom ss)")
for k in ('max','min','nom'):
    print("  %s ss: run10 %d, eco %d" % (k, len(parse(f"{O}/{A}_{k}_075.rpt")), len(parse(f"{O}/{B}_{k}_075.rpt"))))
worst=(-9,None); onlyE=onlyR=0; cand={}
for k in ('max','min','nom'):
    R={p:v for p,v in parse(f"{O}/{A}_{k}_030.rpt").items() if drv(p)}
    E={p:v for p,v in parse(f"{O}/{B}_{k}_030.rpt").items() if drv(p)}
    for p in set(R)&set(E):
        if E[p]-R[p]>worst[0]: worst=(E[p]-R[p],f"{p} {k} {R[p]:.3f}->{E[p]:.3f}")
    onlyE+=len(set(E)-set(R)); onlyR+=len(set(R)-set(E))
    for db,D in (('run10',R),('eco',E)):
        for p,v in D.items():
            i=p.split('/')[0]
            if v>cand.get(i,(0,))[0]: cand[i]=(v,k,db)
    print("  %s ss: driver pins >=0.30 ns run10 %d eco %d; _21821_/Y run10 %s eco %s" % (k,len(R),len(E),R.get('_21821_/Y','<0.30'),E.get('_21821_/Y','<0.30')))
th=0.75-2*worst[0]
print("== 3. worst increase %.3f ns (%s); pins >=0.30 only in eco %d, only in run10 %d; threshold 0.75 - 2 x %.3f = %.3f ns" % (worst[0],worst[1],onlyE,onlyR,worst[0],th))
cells={}
for l in open(NL):
    m=re.match(r'^\s*(sky130_fd_sc_hd__\S+)\s+(\S+)\s+\(',l)
    if m: cells[m.group(2)]=m.group(1)
lib=open(LIB).read()
L=sorted([(v,i,k,db) for i,(v,k,db) in cand.items() if v>=th],reverse=True)
bad=0; sw=[]
print("== 4. drivers at or above %.3f ns at any ss corner: %d" % (th,len(L)))
for v,i,k,db in L:
    c=cells.get(i,'NOT_IN_NETLIST'); m=re.match(r'^(.*)_1$',c); x2=m.group(1)+'_2' if m else 'NONE ('+c.split('__')[-1]+')'
    ok=bool(m) and ('cell ("%s")' % x2) in lib
    if not ok: bad+=1
    else: sw.append(f"{i} {x2}")
    print("  %-14s %-32s %.3f %s %-5s -> %s %s" % (i,c,v,k,db,x2,'ok' if ok else 'MISSING'))
open(f"{O}/swaps.txt","w").write(" ".join(sw)+"\n")
print("== 5. stop rule: drivers %d (limit 25), missing x2 %d -> %s" % (len(L),bad,"STOP, ask" if len(L)>25 or bad else "PASS"))
print("   swaps written to %s/swaps.txt (%d pairs)" % (O,len(sw)))
