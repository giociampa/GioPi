#!/bin/bash

if [ "$(ls -1 zzzz* 2>/dev/null | wc -l)" = "0" ]; then exit; fi

while true ; do
	clear
	ls -l *.log *.txt *.run pass* 2>/dev/null | grep -v README
	for f in giopi giotst gmppi gmptst giopid giotstd gmppid gmptstd ; do
		if [ -e $f ]; then
			echo
			echo $f
			grep -H $f zzzz* | grep -E "Split|Comb" | sed "s/:/ /" | sort -n -k2 | tail
			echo
			grep -H $f zzzz* | tr ":" " " | sort -n -k2 | tail -n1
			grep -H $f zzzz* | tr ":" " " | sort -n -k4 | tail -n1
		fi
	done
	sleep 5
done
