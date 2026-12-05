set pagination off
set confirm off
set breakpoint pending on
handle SIGSEGV stop print nopass
break main
run > sim_gdb3.log 2>&1
printf "\n== at main, arming the watchpoint on __tevdat_1079+1296\n"
delete 1
set $t = 0x306eaa0
watch -l *(unsigned long *)0x306ead0 if *(unsigned long *)&__simtime == 5304590582
continue
echo \n== first stop (watchpoint hit, or SIGSEGV if it never fired)\n
printf "simtime %lu pc 0x%lx\n", *(unsigned long *)&__simtime, $pc
info symbol $pc
bt 8
x/3i $pc
printf "tevp 0x306eaa0: etime %lu trigger %u enterptr 0x%lx tenxtp 0x%lx teprevp 0x%lx\n", *(unsigned long *)($t + 0x30), *(unsigned int *)($t + 0x10), *(unsigned long *)($t + 0x18), *(unsigned long *)($t + 0x48), *(unsigned long *)($t + 0x50)
set $c = *(unsigned long *)&__cur_tevp
set $e = *(unsigned long *)&__cur_te_endp
printf "__cur_tevp 0x%lx  __cur_te_endp 0x%lx  rdi 0x%lx  rsi 0x%lx\n", $c, $e, $rdi, $rsi
set $p = *(unsigned long *)($t + 0x50)
if $p > 0
printf "prev 0x%lx: etime %lu enterptr 0x%lx tenxtp 0x%lx teprevp 0x%lx\n", $p, *(unsigned long *)($p + 0x30), *(unsigned long *)($p + 0x18), *(unsigned long *)($p + 0x48), *(unsigned long *)($p + 0x50)
info symbol *(unsigned long *)($p + 0x18)
end
set $n = *(unsigned long *)($t + 0x48)
if $n > 0
printf "next 0x%lx: etime %lu enterptr 0x%lx tenxtp 0x%lx teprevp 0x%lx\n", $n, *(unsigned long *)($n + 0x30), *(unsigned long *)($n + 0x18), *(unsigned long *)($n + 0x48), *(unsigned long *)($n + 0x50)
info symbol *(unsigned long *)($n + 0x18)
end
if $c > 0
printf "cur 0x%lx: etime %lu enterptr 0x%lx tenxtp 0x%lx teprevp 0x%lx\n", $c, *(unsigned long *)($c + 0x30), *(unsigned long *)($c + 0x18), *(unsigned long *)($c + 0x48), *(unsigned long *)($c + 0x50)
info symbol *(unsigned long *)($c + 0x18)
end
if $e > 0
printf "endp 0x%lx: etime %lu enterptr 0x%lx tenxtp 0x%lx\n", $e, *(unsigned long *)($e + 0x30), *(unsigned long *)($e + 0x18), *(unsigned long *)($e + 0x48)
end
info breakpoints
echo \n== done, killing the simulator\n
kill
quit
