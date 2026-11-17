import pya
a = pya.Layout(); a.read(src); b = pya.Layout(); b.read(dst)
ev, cur, lay = [], [''], ['']
d = pya.LayoutDiff()
d.on_begin_cell(lambda ca, cb: cur.__setitem__(0, (ca or cb).name))
d.on_begin_layer(lambda li, ia, ib: lay.__setitem__(0, '%d/%d' % (li.layer, li.datatype)))
for kind in ('box', 'polygon', 'path', 'text', 'edge'):
    for side in ('a', 'b'):
        getattr(d, 'on_%s_in_%s_only' % (kind, side))(lambda s, p, k=kind, sd=side: ev.append((k, sd, cur[0], lay[0], str(s))))
d.on_instance_in_a_only(lambda i, p: ev.append(('inst', 'a', cur[0], '', str(i))))
d.on_instance_in_b_only(lambda i, p: ev.append(('inst', 'b', cur[0], '', str(i))))
d.on_cell_in_a_only(lambda c: ev.append(('cell', 'a', c.name, '', '')))
d.on_cell_in_b_only(lambda c: ev.append(('cell', 'b', c.name, '', '')))
eq = d.compare(a, b, pya.LayoutDiff.Verbose | pya.LayoutDiff.SmartCellMapping)
print('DIFF equal', eq, 'events', len(ev))
for e in ev[:10]: print('DIFF', e)
