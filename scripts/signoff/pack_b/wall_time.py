import glob, os, sys, time
run = sys.argv[1]; st = []
def secs(s):
    h, m, x = s.strip().split(":"); return int(h) * 3600 + int(m) * 60 + float(x)
ndirs = len([d for d in glob.glob(os.path.join(run, "[0-9]*-*")) if os.path.isdir(d)])
for p in glob.glob(os.path.join(run, "[0-9]*-*", "runtime.txt")):
    try: r = secs(open(p).read())
    except ValueError: continue
    e = os.path.getmtime(p); st.append((e - r, e, r, os.path.basename(os.path.dirname(p))))
st.sort()
wall = st[-1][1] - st[0][0]; tot = sum(x[2] for x in st)
gaps = []; prev = st[0][1]
for s, e, r, n in st[1:]:
    if s > prev: gaps.append((s - prev, n))
    prev = max(prev, e)
gaps.sort(reverse=True)
print("   %s: %d step folders, %d with runtime.txt; first start %s, last end %s; wall %.1f min; sum of step runtimes %.1f min; time between steps %.1f min (%d gaps); largest gaps: %s" % (os.path.basename(run), ndirs, len(st), time.strftime("%H:%M:%S", time.localtime(st[0][0])), time.strftime("%H:%M:%S", time.localtime(st[-1][1])), wall / 60, tot / 60, sum(g for g, _ in gaps) / 60, len(gaps), ", ".join("before %s %.0f s" % (n, g) for g, n in gaps[:4])))
