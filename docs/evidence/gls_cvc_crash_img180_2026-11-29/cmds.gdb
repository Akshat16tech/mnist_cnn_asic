set pagination off
set confirm off
handle SIGSEGV stop print
run > sim_gdb.log 2>&1
echo \n== backtrace\n
bt 25
echo \n== simtime\n
p __simtime
echo \n== faulting instruction\n
x/6i $pc
info registers rip rsp
