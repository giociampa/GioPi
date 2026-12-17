#!/bin/bash

ls -1 *.log | sort -n | while read log ; do
  txt="${log%.log}.txt"
  if [ -e "${txt}" ] ; then
    zzzz=""
    digits=""
    for check in "$(echo ${log} | cut -d- -f1)" "$(echo ${log} | cut -d- -f1 | cut -c-3)"; do
      if [ -e "zzzz-${check}.txt" ]; then digits=${check}; zzzz="zzzz-${digits}.txt"; fi
    done
    if [ "${zzzz}" != "" ]; then
      digits=$((${digits} / 1000000))
      exec=$(echo ${log} | cut -d- -f2 | cut -d\. -f1)

      fast=2130706432 # Fastmem
      mint=5685248    # MiNT etc
      test=$(du -b ${exec}* | tail -1)
      size=$(echo "${test}" | cut -f1)
      what=$(echo "${test}" | cut -f2)
      isST=$(echo "${what}" | grep ".ttp$")
      isPC=$(echo "${what}" | grep ".exe$")
      if [ "${isST}" != "" ]; then
        heap=131072   # ST stack
      elif [ "${isPC}" != "" ]; then
        heap=16777216 # PC stack
      else
        heap=8388608  # Linux stack
      fi
      used=$(sort -n ${zzzz} | grep ${exec} | tail -1 | cut -d\  -f1)
      calc=$(( ${digits} * (${fast} - ${mint} - ${size} - ${heap}) / ${used}))
      printf "%-5s %-16s %10s %5s\n" "${digits}" "${exec}" "${used}" "${calc}"
    fi
  fi
done
