"""Build STA scripts that match the SDF simulation's conditions from the signoff Pack A script.
Keeps only the read/link lines of the source script (its report lines write into the repo), points
read_sdc at an edited SDC copy, and appends its own reports to files under the output dir.
Usage: mk_sta.py packA_script.tcl signoff.sdc outdir"""
import re, sys, os
src, sdc, out = sys.argv[1:4]
keep = [l for l in open(src).read().splitlines()
        if re.match(r'\s*(read_liberty|read_verilog|link_design|read_spef|read_sdc|set_cmd_units|read_db)\b', l)]
assert any(l.strip().startswith('read_sdc') for l in keep) and any('read_spef' in l for l in keep), 'unexpected source script'
S = open(sdc).read()
def variant(name, period, unc, derate):
    s = S
    s, k1 = re.subn(r'(?m)^(create_clock -name clk -period )30\.0( \[get_ports clk\])', r'\g<1>%s\2' % period, s)
    assert k1 == 1, 'create_clock line'
    if not unc:
        s, k2 = re.subn(r'(?m)^(set_clock_uncertainty -(setup|hold) +)[0-9.]+', r'\g<1>0.0', s); assert k2 == 2, 'uncertainty lines'
    if not derate:
        s, k3 = re.subn(r'(?m)^(set_timing_derate .*)$', r'# removed for sim-matched STA: \1', s); assert k3 == 2, 'derate lines'
    sp = os.path.join(out, name + '.sdc'); open(sp, 'w').write(s)
    L = []
    for l in keep:
        if l.strip().startswith('read_sdc'):
            L += [re.sub(r'read_sdc\s+\S+', 'read_sdc ' + sp, l), 'set_propagated_clock [all_clocks]']   # as Pack A
        else: L.append(l)
    if not derate: L.append('unset_timing_derate')
    rp = os.path.join(out, name)
    L += ['report_worst_slack -max -digits 3 > %s_wns.txt' % rp,
          'report_tns -digits 3 >> %s_wns.txt' % rp,
          'if {[catch {report_checks -path_delay max -format end -slack_max 0 -group_count 100000 > %s_viol.txt}]} {report_checks -path_delay max -format end -slack_max 0 -group_path_count 100000 > %s_viol.txt}' % (rp, rp),
          'report_checks -path_delay max -format full_clock_expanded -digits 3 > %s_worst.txt' % rp,
          'report_checks -path_delay max -through [get_pins _40546_/Q] -format full -digits 3 > %s_arc40546.txt' % rp,
          'report_checks -path_delay max -to [get_pins _41427_/D] -format full -digits 3 > %s_to41427.txt' % rp]
    open(rp + '.tcl', 'w').write('\n'.join(L) + '\nexit\n')
    return rp + '.tcl'
for v in [('p30_sign', '30.0', True, True), ('p25_sign', '25.0', True, True),
          ('p25_simlike', '25.0', False, False), ('p30_simlike', '30.0', False, False), ('p12_simlike', '12.0', False, False)]:
    print(variant(*v))
