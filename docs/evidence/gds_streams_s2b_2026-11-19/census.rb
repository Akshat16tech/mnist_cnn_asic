ly = RBA::Layout.new
ly.read($inp)
File.open($out, "w") do |f|
  f.puts "file #{$inp} dbu #{ly.dbu} cells #{ly.cells} top #{ly.top_cell.name}"
  ly.layer_indexes.each do |li|
    info = ly.get_info(li); n = 0
    ly.each_cell { |c| n += c.shapes(li).size }
    f.puts "layer #{info.layer}/#{info.datatype} #{n}"
  end
  ni = 0; ly.each_cell { |c| c.each_inst { |i| ni += i.size } }
  f.puts "instances #{ni}"
  ly.each_cell { |c| f.puts "cell #{c.name}" }
end
