# pool.sh WAITPG
# Waits until process group WAITPG has ended (0 = do not wait), then takes
# "corner image" lines from pool/queue.txt one at a time. An image is taken only
# if result.csv has no MATCH row for it at that corner and mkdir of its claim
# folder succeeds (mkdir is atomic, so two workers never take the same image).
# DRY=1 prints what it would take and creates no claims.
set -u
cd "$HOME/s_v11b" || exit 1
W=${1:?give the process group to wait for, or 0}
Q=$HOME/s_v11b/pool/queue.txt; K=$HOME/s_v11b/pool/claims
[ -f "$Q" ] && [ -d "$K" ] || { echo "no $Q or $K"; exit 1; }
if [ "$W" != 0 ]; then
  echo "$(date '+%F %T') waiting for group $W"
  while kill -0 -- -"$W" 2>/dev/null; do sleep 30; done
fi
echo "$(date '+%F %T') pulling from $Q"
n=0
while read -r c i <&3; do
  [ -n "${c:-}" ] && [ -n "${i:-}" ] || continue
  if grep -F "sdf:$c@15.5," result.csv | grep -F "image=$i " | grep -qF " MATCH "; then continue; fi
  if [ "${DRY:-0}" = 1 ]; then
    [ -d "$K/${c}_$i" ] && continue
    echo "would take $c $i"; n=$((n+1)); continue
  fi
  mkdir "$K/${c}_$i" 2>/dev/null || continue
  echo "$(date '+%F %T') take $c $i"; n=$((n+1))
  CORNER=$c FIRST=$i LAST=$i bash ./v11c.sh < /dev/null || echo "$(date '+%F %T') $c image $i not MATCH or violations"
done 3< "$Q"
echo "$(date '+%F %T') queue done, $n taken"
