#!/bin/sh
L=$1
echo "sha256 $(sha256sum $L | cut -d' ' -f1)"
echo "internal_power groups $(grep -c 'internal_power' $L)"
echo "rise/fall_power values:"; grep -A1 -E 'rise_power|fall_power' $L | grep -o 'values("[^"]*")' | sort | uniq -c
echo "when conditions:"; grep -o 'when : "[^"]*"' $L | sort | uniq -c
echo "period and pulse width:"; grep -A3 -E 'minimum_period|min_pulse_width' $L | grep -o 'values("[^"]*")' | sort | uniq -c
