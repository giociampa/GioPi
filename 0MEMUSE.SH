what=$1

done=0
most=0
when=""
skip=1
fail=0
while true ; do
  line=$(ps -eo size,comm | grep -E "$what" | grep -v grep)
  if [ $skip -eq 0 -a $fail -gt 2 -a "$line" = "" ]; then
    exit
  elif [ "$line" = "" ]; then
    fail=$(( $fail + 1 ))
  elif [ "$line" != "" ]; then
    skip=0
	fail=0
    size=$(echo $line | cut -d\  -f1)
    what=$(echo $line | cut -d\  -f2-)
    last=$(cat *.run 2>/dev/null)
    if [ $size -gt $most ]; then most=$size; when=$last; fi
    printf "%-20s  %10s  %-30s  %10s  %-30s\n" "$what" "$size"  "$last" "$most" "$when"
  fi
  sleep 1
done
