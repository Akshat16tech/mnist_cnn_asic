import sys, xml.etree.ElementTree as ET
f, n, rc = sys.argv[1], sys.argv[2], int(sys.argv[3])
try: cs = list(ET.parse(f).getroot().iter('testcase'))
except Exception as e: print(n, 'NO RESULTS', repr(e)[:80], 'make rc', rc); sys.exit(1)
fl = sum(1 for c in cs if c.find('failure') is not None or c.find('error') is not None)
sk = sum(1 for c in cs if c.find('skipped') is not None)
print(n, 'tests', len(cs), 'pass', len(cs) - fl - sk, 'fail', fl, 'skip', sk, 'make rc', rc)
sys.exit(1 if fl or rc or len(cs) == 0 else 0)
