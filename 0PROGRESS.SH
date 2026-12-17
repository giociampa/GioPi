#!/bin/bash

SLEEP=5
NUMLINE=1
ONEPASS=""
ALLFILT="Split Comb Divide Root Mult Write"
USEFILT=""
USETHIS=""
SKIPUSE=""
CLRSCRN=""

while getopts "i:s:n:f:c10?" opt
do
  case ${opt} in
    i) USETHIS="${OPTARG}"; ONEPASS="ONEPASS"; SKIPUSE="SKIPUSE";;
    s) if [ -z "$(echo ${OPTARG} | tr -d '[0-9]')" ]; then SLEEP=${OPTARG}; fi;;
    n) if [ -z "$(echo ${OPTARG} | tr -d '[0-9]')" ]; then NUMLINE=${OPTARG}; fi;;
    f) USEFILT="${USEFILT} ${OPTARG}";;
    c) CLRSCRN="CLRSCRN";;
    1) ONEPASS="ONEPASS";;
    0) ONEPASS=""; SKIPUSE="";;
    ?) echo "Usage: $0 [-s sleep] [-n NUMLINE] [-f filter] [-1|-0]"; exit 1;;
  esac
done

if [ "${USEFILT}" = "" ]; then USEFILT="${ALLFILT}"; fi

ARANYM=$(uname -a | grep -i ARANYM)
if [ "${ARANYM}" = "" ]; then
  ARANYM=$(echo $PWD | grep -i ARANYM)
fi
if [ "${ARANYM}" = "" ]; then
  FILELIST="giopi giotst gmppi gmptst giopid giotstd gmppid gmptstd"
else
  FILELIST="gio*.ttp gmp*.ttp"
fi

gotone=0

while true; do
  if [ "$ONEPASS" = "" -o "${CLRSCRN}" = "CLRSCRN" ]; then clear; fi

  ZEDFILE="NONE"
  for TEST in "zzzz.txt" "ZZZZ.TXT" "${USETHIS}"; do
    if [ "${TEST}" != "" -a -e ${TEST} ]; then
      SIZE=$(du -b ${TEST} | cut -f1)
      if [ ${SIZE} -gt 0 ]; then ZEDFILE=${TEST}; fi
    fi
  done

  if [ "${ZEDFILE}" = "NONE" ]; then
    if [ "${gotone}" = "0" ]; then sleep ${SLEEP}; continue; fi
    exit 0
  fi
  gotone=1

  last=$(tail -n 1 ${ZEDFILE} | grep "Finished")
  printf "Viewing: %s\n" "${ZEDFILE}"

  if [ "${SKIPUSE}" != "SKIPUSE" ]; then
    if [ -e "running.txt" ]; then printf "%s\n" "$(cat running.txt)"; fi
    for run in *.run; do
      check=$(echo ${run} | tr -d '[0-9]' | sed "s/.run//")
      if [ -z "${check}" ]; then printf "Current: %s\n" "$(cat ${run})"; fi
    done
  fi
  for f in $FILELIST; do
    if [ ! -e "$f" ]; then continue; fi
    n=$(echo $f | cut -d. -f1)
    printf "\n%s\n" "$n"
    if [ "${NUMLINE}" -eq 1 ]; then echo; fi
    for l in ${USEFILT}; do
      gotsome=$(sort -n ${ZEDFILE} | uniq -u | grep $n | grep -i $l | wc -l)
      if [ "${gotsome}" -gt 0 ]; then
        if [ "${NUMLINE}" -gt 1 ]; then echo; fi
        sort -n ${ZEDFILE} | uniq -u | grep $n | grep -i $l | tail -n ${NUMLINE} | while read SORTED; do
          if [ "${SORTED}" != "" ]; then printf "%s %s\n" "$(echo ${SORTED} | cut -d\  -f1)" "$(echo ${SORTED} | cut -d\  -f4-)"; fi
        done
      fi
    done

    ramuse=$(sort -n ${ZEDFILE} | uniq -u | grep $n | tail -n 1)
    if [ "${ramuse}" != "" ]; then printf "\nMem: %s %s\n" "$(echo ${ramuse} | cut -d\  -f1)" "$(echo ${ramuse} | cut -d\  -f4-)"; fi

    tmpuse=$(sort -n -k 3 ${ZEDFILE} | uniq -u | grep $n | tail -n 1)
    if [ "${tmpuse}" != "" ]; then
      if [ "${ramuse}" = "" ]; then echo; fi
      printf "Tmp: %s\n" "$(echo ${tmpuse} | cut -d\  -f3-)"
    fi
  done
  if [ "${ONEPASS}" != "" -o "$last" != "" ]; then exit 0; fi
  sleep ${SLEEP}
done
