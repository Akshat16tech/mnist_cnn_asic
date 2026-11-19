awk '/^COMPONENTS /{c=1;next} /^END COMPONENTS/{c=0} c && $1=="-" {print $3}' "$1" | grep 'decap' | sort | uniq -c | sort -rn
