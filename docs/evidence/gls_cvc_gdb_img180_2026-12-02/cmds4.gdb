set pagination off
set confirm off
set breakpoint pending on
handle SIGSEGV stop print nopass
define dumpall
printf "simtime %lu pc 0x%lx\n", *(unsigned long *)&__simtime, $pc
info symbol $pc
bt 4
printf "p0_hdrp 0x%lx p0_endp 0x%lx cur_tevp 0x%lx cur_te_endp 0x%lx free_pnd0 0x%lx\n", *(unsigned long *)&__p0_te_hdrp, *(unsigned long *)&__p0_te_endp, *(unsigned long *)&__cur_tevp, *(unsigned long *)&__cur_te_endp, *(unsigned long *)&__free_event_pnd0_tevp
printf "E 0x306eaa0: etime %lu trigger %lu tenxtp 0x%lx teprevp 0x%lx\n", *(unsigned long *)0x306ead0, *(unsigned long *)0x306eab0, *(unsigned long *)0x306eae8, *(unsigned long *)0x306eaf0
printf "P 0x2ada720: etime %lu trigger %lu tenxtp 0x%lx teprevp 0x%lx\n", *(unsigned long *)0x2ada750, *(unsigned long *)0x2ada730, *(unsigned long *)0x2ada768, *(unsigned long *)0x2ada770
end
break main
run > sim_gdb4.log 2>&1
printf "\n== at main, arming 4 watchpoints\n"
delete 1
watch -l *(unsigned long *)0x306ead0 if *(unsigned long *)&__simtime == 5304590582
commands
printf "\n== hit: E etime\n"
dumpall
continue
end
watch -l *(unsigned long *)0x306eae8 if *(unsigned long *)&__simtime == 5304590582
commands
printf "\n== hit: E tenxtp\n"
dumpall
continue
end
watch -l *(unsigned long *)0x306eaf0 if *(unsigned long *)&__simtime == 5304590582
commands
printf "\n== hit: E teprevp\n"
dumpall
continue
end
watch -l *(unsigned long *)0x2ada768 if *(unsigned long *)&__simtime == 5304590582
commands
printf "\n== hit: P tenxtp\n"
dumpall
continue
end
info breakpoints
continue
printf "\n== stopped outside the watch commands (SIGSEGV expected)\n"
dumpall
x/3i $pc
info breakpoints
printf "\n== done, killing the simulator\n"
kill
quit
