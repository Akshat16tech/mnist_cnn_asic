read_db /home/ak_4682/scratch/p51/tree/pnr/openlane/runs/p51_19ns/final/odb/mnist_cnn_top.odb
set blk [ord::get_db_block]
foreach i [$blk getInsts] {
  if {[string match sky130_sram* [[$i getMaster] getName]] == 0} { continue }
  foreach it [$i getITerms] {
    set mt [[$it getMTerm] getName]
    if {[string match addr0* $mt] == 0 && [string match addr1* $mt] == 0} { continue }
    set n [$it getNet]; if {$n eq "NULL"} { continue }
    set fo [$n getFirstOutput]
    if {$fo eq "NULL"} { puts "DRV [$i getName]/$mt NONE"; continue }
    puts "DRV [$i getName]/$mt [[$fo getInst] getName] [[[$fo getInst] getMaster] getName] [llength [$n getITerms]]"
  }
}
exit
