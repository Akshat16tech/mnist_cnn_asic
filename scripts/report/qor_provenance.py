#!/usr/bin/env python3
"""Per-run provenance for analysis/ledgers/ledger.csv: config hash, tool and PDK versions, commit.

Usage: python3 scripts/report/qor_provenance.py [--ledger analysis/ledgers/ledger.csv]
       [--out analysis/ledgers/run_provenance.csv]

Run from the repo root. One row per ledger run:
  source               resolved_json if the run directory is on disk, else ledger_only
  resolved_sha256      SHA-256 of the run's resolved.json (full flow config)
  cfg_keys_sha256      SHA-256 of the config columns the ledger recorded
                       (openlane_version .. IO_DELAY_CONSTRAINT, cfg_keys_n keys);
                       always present, but equal hashes do not prove equal configs
  openlane_version     from resolved.json meta, else the ledger
  pdk, scl, pdk_build  from resolved.json; pdk_build is the volare version in PDK_ROOT
  start_epoch          mtime of the first numbered step directory
  commit_before_start  last commit of this repo at or before start_epoch, only for runs
                       inside this repo; an inference, since the run may have used an
                       uncommitted edit
Rerun when archived run directories are reachable again at their run_path.
"""
import argparse, csv, hashlib, json, os, re, subprocess, sys

FIELDS = ['run', 'source', 'resolved_sha256', 'cfg_keys_sha256', 'cfg_keys_n',
          'openlane_version', 'pdk', 'scl', 'pdk_build', 'start_epoch',
          'commit_before_start']


def sha(b):
    return hashlib.sha256(b).hexdigest()


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--ledger', default='analysis/ledgers/ledger.csv')
    ap.add_argument('--out', default='analysis/ledgers/run_provenance.csv')
    a = ap.parse_args()
    if not os.path.isdir('.git'):
        sys.exit('FATAL: run from the repo root')
    rows = list(csv.DictReader(open(a.ledger)))
    hdr = list(rows[0].keys())
    keys = hdr[hdr.index('openlane_version'):hdr.index('IO_DELAY_CONSTRAINT') + 1]
    repo = os.path.abspath('.') + os.sep
    out = []
    for r in rows:
        p = os.path.expanduser(r['run_path'])
        rec = dict.fromkeys(FIELDS, '')
        rec.update(run=r['run'], source='ledger_only', cfg_keys_n=len(keys),
                   cfg_keys_sha256=sha('\n'.join(k + '=' + r[k] for k in keys).encode()),
                   openlane_version=r['openlane_version'], pdk=r['pdk'], scl=r['scl'])
        rj = os.path.join(p, 'resolved.json')
        if os.path.isfile(rj):
            raw = open(rj, 'rb').read()
            cfg = json.loads(raw)
            meta = cfg.get('meta') or {}
            rec.update(source='resolved_json', resolved_sha256=sha(raw),
                       openlane_version=str(meta.get('openlane_version') or rec['openlane_version']),
                       pdk=cfg.get('PDK', rec['pdk']), scl=cfg.get('STD_CELL_LIBRARY', rec['scl']))
            m = re.search(r'versions/([0-9a-f]{7,40})', str(cfg.get('PDK_ROOT', '')))
            rec['pdk_build'] = m.group(1) if m else ''
            steps = sorted(d for d in os.listdir(p)
                           if re.match(r'[0-9]+-', d) and os.path.isdir(os.path.join(p, d)))
            if steps:
                t = int(os.path.getmtime(os.path.join(p, steps[0])))
                rec['start_epoch'] = t
                if os.path.abspath(p).startswith(repo):
                    c = subprocess.run(['git', 'rev-list', '-1', '--before=%d' % t, 'HEAD'],
                                       capture_output=True, text=True).stdout.strip()
                    rec['commit_before_start'] = c[:12]
        out.append(rec)
    with open(a.out, 'w', newline='') as f:
        w = csv.DictWriter(f, fieldnames=FIELDS)
        w.writeheader()
        w.writerows(out)
    n = sum(1 for x in out if x['source'] == 'resolved_json')
    print('runs %d resolved_json %d ledger_only %d distinct cfg_keys %d -> %s'
          % (len(out), n, len(out) - n, len({x['cfg_keys_sha256'] for x in out}), a.out))


if __name__ == '__main__':
    main()
