#!/bin/bash

params=$*
digits=""
dozing=""

while getopts "d:s:1248" opt
do
	case ${opt} in
		d) if [ -z "$(echo ${OPTARG} | tr -d '[0-9]')" ]; then digits=${OPTARG}; fi ;;
		s) if [ -z "$(echo ${OPTARG} | tr -d '[0-9]')" ]; then dozing=${OPTARG}; fi ;;
	esac
done

prevparam=""
for param in ${params} ; do
  if [ "${param}" != "" ]; then
    if [ "${digits}" = "" ]; then
      check=$(echo "${param}" | tr -d "[0-9]")
      if [ "${check}" = "" -a "${prevparam}" != "-d"  -a "${prevparam}" != "-s" ]; then digits=${param}; fi
    fi
    check=$(echo "${param}" | grep -i "^sleep=")
    if [ "${check}" != "" ]; then
      check=$(echo "${param}" | cut -d= -f2 | tr -d "[0-9]")
      if [ "${check}" = "" ]; then dozing=$(echo "${param}" | cut -d= -f2); fi
    fi
    prevparam=${param}
  fi
done

if [ -z "${digits}" ]; then echo "Missing digits parameter"; exit 0; fi

aranym=$(uname -a | grep -i aranym)
if [ "$aranym" = "" ]; then aranym=$(echo $PWD | grep -i aranym); fi
virtual=$(uname -a | grep -i bernadette)

if [ "$aranym" != "" ]; then
  FILELIST="gio*.ttp gmp*.ttp"
elif [ "$virtual" != "" ]; then
  FILELIST="gio*.exe gmp*.exe"
else
  FILELIST="giopi giotst gmppi gmptst giopid giotstd gmppid gmptstd"
fi

function process () {
  local runthis=$1
  if [ -e "${runthis}" ]; then
    stripped="${runthis%.ttp}"
    running="${digits}-${stripped}"

    echo "Running: ${stripped} ${params}" | tee running.txt
    ./${runthis} ${params}

    for ext in log raw run tmp txt ; do
      if [ -e "${digits}.${ext}" ]; then mv "${digits}.${ext}" "${running}.${ext}"; fi
      if [ -e "pi.${ext}" ]; then mv "pi.${ext}" "${running}.${ext}"; fi
    done

    for part in p q t ; do
      if [ -e "pass-9-${part}.tmp" ]; then mv "pass-9-${part}.tmp" "${running}-9-${part}.tmp"; fi
    done

    if [ -e "ZZZDEBUG.TXT" ]; then mv "ZZZDEBUG.TXT" "${running}-ZZZDEBUG.TXT"; fi

    echo "Finished: ${stripped} ${params}" | tee running.txt
    echo
  fi
}

echo > running.txt
firstone=1
for source in $FILELIST ; do
  if [ $firstone -eq 1 ]; then
    firstone=0
  elif [ ! -z "${dozing}" ]; then
    echo "Sleeping:" | tee running.txt
    sleep "${dozing}"
    echo
  fi
  process "${source}"
done
rm -f running.txt 2>/dev/null
