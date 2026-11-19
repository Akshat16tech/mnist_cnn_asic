ly = RBA::Layout.new
ly.read($gds)
d = ly.dbu
m2 = ly.layer(69, 20)
v1 = ly.layer(68, 44)
v2 = ly.layer(69, 44)
t2 = ly.layer(69, 5)
ib = RBA::DBox.new(12.77, 0.0, 12.91, 42.62).to_itype(d)
top = ly.top_cell
puts "top #{top.name} dbu #{d}"
ly.each_cell do |c|
  next unless c.name =~ /control_logic_r$/
  puts "cell #{c.name}"
  r2 = RBA::Region.new(c.begin_shapes_rec(m2))
  r2.merge
  hit = r2.interacting(RBA::Region.new(ib))
  hit.each { |p| puts "m2 merged poly bbox #{p.bbox.to_dtype(d)} points #{p.num_points}" }
  rv = RBA::Region.new(c.begin_shapes_rec(v1)) + RBA::Region.new(c.begin_shapes_rec(v2))
  puts "m2 polys at box #{hit.count} with via1 or via2 #{hit.interacting(rv).count}"
  it = c.begin_shapes_rec_touching(t2, ib)
  until it.at_end?
    puts "met2 label #{it.shape.text_string}" if it.shape.is_text?
    it.next
  end
  n = 0
  ii = top.begin_instances_rec
  until ii.at_end?
    n += 1 if ii.inst_cell.name == c.name
    ii.next
  end
  puts "placements under #{top.name}: #{n}"
end
