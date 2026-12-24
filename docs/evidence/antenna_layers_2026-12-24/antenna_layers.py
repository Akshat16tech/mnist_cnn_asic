#!/usr/bin/env python3
"""Count antenna violations by layer in check_antennas reports. Usage: antenna_layers.py REPORT..."""
import collections, hashlib, re, sys
for p in sys.argv[1:]:
    text = open(p).read(); by_layer = collections.Counter(); nets = set(); pins = set(); net = pin = layer = ratio = None
    for line in text.split('\n'):
        name = re.match(r'\s*(Net|Pin|Layer):\s*(\S+)', line); got = re.search(r'area ratio:\s*([\d.]+)', line); limit = re.search(r'Required ratio:\s*([\d.]+)', line)
        if name and name.group(1) == 'Net': net = name.group(2)
        elif name and name.group(1) == 'Pin': pin = name.group(2)
        elif name: layer = name.group(2)
        elif got: ratio = float(got.group(1))
        elif limit and float(limit.group(1)) > 0 and ratio > float(limit.group(1)): by_layer[layer] += 1; nets.add(net); pins.add((net, pin))
    print(p.split('/')[-3], 'sha256', hashlib.sha256(text.encode()).hexdigest()[:16], 'nets', len(nets), 'pins', len(pins), ' '.join('%s %d' % (k, by_layer[k]) for k in sorted(by_layer)))
