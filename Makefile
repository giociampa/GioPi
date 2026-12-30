TIMESTAMP = $(shell date +%Y%m%d-%H%M)
BUILDDATE = -DBUILDDATE=\"${TIMESTAMP}\"

ALLFILES = giopi giotst gmppi gmptst giopid giotstd gmppid gmptstd compare dat2txt raw2txt *.ttp *.exe *.dll *.zip
SRCFILES = giopi.c getdigits.c logging.c tmpfiles.c split.c root10005.c divide.c convert.c output.c
GMPFILES = gmppi.c getdigits.c logging.c tmpfiles.c binary.c root10005.c divide.c convert.c output.c
CMPFILES = compare.c logging.c
DATFILES = dat2txt.c convert.c logging.c
RAWFILES = raw2txt.c getdigits.c logging.c convert.c

LOCALGCC = gcc
LOCSTRIP = strip
ATARIGCC = m68k-atari-mint-gcc
M68STRIP = m68k-atari-mint-strip
STACKTOS = -Wl,--stack,131072
STACKEXE = -Wl,--stack,16777216
STACKLOC = $(shell which x86_64-pc-cygwin-gcc 2>/dev/null | rev | cut -d\/ -f1 | rev | sed 's|x86_64-pc-cygwin-gcc|${STACKEXE}|')

FLAGSALL = -fomit-frame-pointer -ffast-math -O3 -lm
FLAGSLOC = ${FLAGSALL} ${STACKLOC} -lgmp
FLAGS000 = ${FLAGSALL} ${STACKTOS} -lgmp -DBUILDTYPE=\"68000\" -m68000 -msoft-float
FLAGS040 = ${FLAGSALL} ${STACKTOS} -lgmp40 -DBUILDTYPE=\"68040\" -m68040 -mhard-float
FLAGSTST = -DTESTING

LOCALZIP = README.txt giopi gmppi compare dat2txt raw2txt
ATARIZIP = README.txt giopi*.ttp gmppi*.ttp compare*.ttp dat2txt*.ttp raw2txt*.ttp
WIN64ZIP = README.txt giopi*.exe gmppi*.exe compare*.exe dat2txt*.exe raw2txt*.exe *.dll

# --------------------------------------------------------------------------------------------------

local: giopi giotst gmppi gmptst compare dat2txt raw2txt

giopi: ${SRCFILES}
	${LOCALGCC} ${SRCFILES} ${FLAGSLOC} ${BUILDDATE} -DBUILDNAME=\"GioPi\" -o $@
	@${LOCSTRIP} $@ ||:
	@chmod +x $@ ||:

giotst: ${SRCFILES}
	${LOCALGCC} ${SRCFILES} ${FLAGSLOC} ${BUILDDATE} -DBUILDNAME=\"GioTst\" -o $@ ${FLAGSTST}
	@${LOCSTRIP} $@ ||:
	@chmod +x $@ ||:

gmppi: ${GMPFILES}
	${LOCALGCC} ${GMPFILES} ${FLAGSLOC} ${BUILDDATE} -DBUILDNAME=\"GMPpi\" -o $@
	@${LOCSTRIP} $@ ||:
	@chmod +x $@ ||:

gmptst: ${GMPFILES}
	${LOCALGCC} ${GMPFILES} ${FLAGSLOC} ${BUILDDATE} -DBUILDNAME=\"GMPpi\" -o $@ ${FLAGSTST}
	@${LOCSTRIP} $@ ||:
	@chmod +x $@ ||:

compare: ${CMPFILES}
	${LOCALGCC} ${CMPFILES} ${FLAGSLOC} ${BUILDDATE} -o $@
	@${LOCSTRIP} $@ ||:
	@chmod +x $@ ||:

dat2txt: ${DATFILES}
	${LOCALGCC} ${DATFILES} ${FLAGSLOC} ${BUILDDATE} -o $@
	@${LOCSTRIP} $@ ||:
	@chmod +x $@ ||:

raw2txt: ${RAWFILES}
	${LOCALGCC} ${RAWFILES} ${FLAGSLOC} ${BUILDDATE} -o $@
	@${LOCSTRIP} $@ ||:
	@chmod +x $@ ||:

# --------------------------------------------------------------------------------------------------

debug: giopid giotstd gmppid gmptstd

giopid: ${SRCFILES}
	${LOCALGCC} ${SRCFILES} ${FLAGSLOC} ${BUILDDATE} -DBUILDNAME=\"GioPi-Debug\" -o $@ -g
	@chmod +x $@ ||:

giotstd: ${SRCFILES}
	${LOCALGCC} ${SRCFILES} ${FLAGSLOC} ${BUILDDATE} -DBUILDNAME=\"GioTst-Debug\" -o $@ -g ${FLAGSTST}
	@chmod +x $@ ||:

gmppid: ${GMPFILES}
	${LOCALGCC} ${GMPFILES} ${FLAGSLOC} ${BUILDDATE} -DBUILDNAME=\"GMPpi-Debug\" -o $@ -g
	@chmod +x $@ ||:

gmptstd: ${GMPFILES}
	${LOCALGCC} ${GMPFILES} ${FLAGSLOC} ${BUILDDATE} -DBUILDNAME=\"GMPpi-Debug\" -o $@ -g ${FLAGSTST}
	@chmod +x $@ ||:

# --------------------------------------------------------------------------------------------------

atari: m68000 m68040

# --------------------------------------------------------------------------------------------------

m68000: giopi00.ttp giotst0.ttp gmppi00.ttp gmptst0.ttp compare0.ttp dat2txt0.ttp raw2txt0.ttp

giopi00.ttp: ${SRCFILES}
	${ATARIGCC} ${SRCFILES} ${FLAGS000} ${BUILDDATE} -DBUILDNAME=\"GioPi\" -o $@
	@${M68STRIP} $@ ||:
	@chmod +x $@ ||:

giotst0.ttp: ${SRCFILES}
	${ATARIGCC} ${SRCFILES} ${FLAGS000} ${BUILDDATE} -DBUILDNAME=\"GioTst\" -o $@ ${FLAGSTST}
	@${M68STRIP} $@ ||:
	@chmod +x $@ ||:

gmppi00.ttp: ${GMPFILES}
	${ATARIGCC} ${GMPFILES} ${FLAGS000} ${BUILDDATE} -DBUILDNAME=\"GMPpi\" -o $@
	@${M68STRIP} $@ ||:
	@chmod +x $@ ||:

gmptst0.ttp: ${GMPFILES}
	${ATARIGCC} ${GMPFILES} ${FLAGS000} ${BUILDDATE} -DBUILDNAME=\"GMPpi\" -o $@ ${FLAGSTST}
	@${M68STRIP} $@ ||:
	@chmod +x $@ ||:

compare0.ttp: ${CMPFILES}
	${ATARIGCC} ${CMPFILES} ${FLAGS000} ${BUILDDATE} -o $@
	@${M68STRIP} $@ ||:
	@chmod +x $@ ||:

dat2txt0.ttp: ${DATFILES}
	${ATARIGCC} ${DATFILES} ${FLAGS000} ${BUILDDATE} -o $@
	@${M68STRIP} $@ ||:
	@chmod +x $@ ||:

raw2txt0.ttp: ${RAWFILES}
	${ATARIGCC} ${RAWFILES} ${FLAGS000} ${BUILDDATE} -o $@
	@${M68STRIP} $@ ||:
	@chmod +x $@ ||:

# --------------------------------------------------------------------------------------------------

m68040: giopi40.ttp giotst4.ttp gmppi40.ttp gmptst4.ttp compare4.ttp dat2txt4.ttp raw2txt4.ttp

giopi40.ttp: ${SRCFILES}
	${ATARIGCC} ${SRCFILES} ${FLAGS040} ${BUILDDATE} -DBUILDNAME=\"GioPi\" -o $@
	@${M68STRIP} $@ ||:
	@chmod +x $@ ||:

giotst4.ttp: ${SRCFILES}
	${ATARIGCC} ${SRCFILES} ${FLAGS040} ${BUILDDATE} -DBUILDNAME=\"GioTst\" -o $@ ${FLAGSTST}
	@${M68STRIP} $@ ||:
	@chmod +x $@ ||:

gmppi40.ttp: ${GMPFILES}
	${ATARIGCC} ${GMPFILES} ${FLAGS040} ${BUILDDATE} -DBUILDNAME=\"GMPpi\" -o $@
	@${M68STRIP} $@ ||:
	@chmod +x $@ ||:

gmptst4.ttp: ${GMPFILES}
	${ATARIGCC} ${GMPFILES} ${FLAGS040} ${BUILDDATE} -DBUILDNAME=\"GMPpi\" -o $@ ${FLAGSTST}
	@${M68STRIP} $@ ||:
	@chmod +x $@ ||:

compare4.ttp: ${CMPFILES}
	${ATARIGCC} ${CMPFILES} ${FLAGS040} ${BUILDDATE} -o $@
	@${M68STRIP} $@ ||:
	@chmod +x $@ ||:

dat2txt4.ttp: ${DATFILES}
	${ATARIGCC} ${DATFILES} ${FLAGS040} ${BUILDDATE} -o $@
	@${M68STRIP} $@ ||:
	@chmod +x $@ ||:

raw2txt4.ttp: ${RAWFILES}
	${ATARIGCC} ${RAWFILES} ${FLAGS040} ${BUILDDATE} -o $@
	@${M68STRIP} $@ ||:
	@chmod +x $@ ||:

# --------------------------------------------------------------------------------------------------

release:
	gh release create "${TIMESTAMP}" --notes "${TIMESTAMP} release" giopi-*-linux.zip giopi-*-atari.zip giopi-*-win64.zip

# --------------------------------------------------------------------------------------------------

zipfiles: linux.zip atari.zip win64.zip
	@du -b *.zip ||:

linux.zip: local
	@echo Creating giopi-${TIMESTAMP}-linux.zip ||:
	@7z a -tzip -mx=9 giopi-${TIMESTAMP}-linux.zip ${LOCALZIP} 1>/dev/null 2>/dev/null ||:

atari.zip: atari
	@echo Creating giopi-${TIMESTAMP}-atari.zip ||:
	@7z a -tzip -mx=9 giopi-${TIMESTAMP}-atari.zip ${ATARIZIP} 1>/dev/null 2>/dev/null ||:

win64.zip: win64
	@echo Creating giopi-${TIMESTAMP}-win64.zip ||:
	@7z a -tzip -mx=9 giopi-${TIMESTAMP}-win64.zip ${WIN64ZIP} 1>/dev/null 2>/dev/null ||:

# --------------------------------------------------------------------------------------------------

copydlls:
	@echo "Copying DLL files" ||:
	@find /usr -iname "*msys-2*.dll" -exec cp "{}" . \; 1>/dev/null 2>/dev/null ||:
	@find /usr -iname "*gmp*.dll" -exec cp "{}" . \; 1>/dev/null 2>/dev/null ||:

copylocal: local
	@echo "Copying files" ||:
	@cp compare ~/bin/0compare 1>/dev/null 2>/dev/null ||:
	@cp dat2txt ~/bin/0dat2txt 1>/dev/null 2>/dev/null ||:
	@cp raw2txt ~/bin/0raw2txt 1>/dev/null 2>/dev/null ||:
	@mkdir -p ${HOME}/Source/testing/local/ 1>/dev/null 2>/dev/null ||:
	@cp giopi giotst gmppi gmptst ~/Source/testing/local/ 1>/dev/null 2>/dev/null ||:

copywin64: copydlls
	@echo "Copying files" ||:
	@cp *.dll /z/Source/gio-pi/ 1>/dev/null 2>/dev/null ||:
	@cp *.exe /z/Source/gio-pi/ 1>/dev/null 2>/dev/null ||:
	@mkdir -p /z/Source/testing/win64/
	@cp *.dll /z/Source/testing/win64/ 1>/dev/null 2>/dev/null ||:
	@cp *.exe /z/Source/testing/win64/ 1>/dev/null 2>/dev/null ||:
	@mkdir -p ${HOME}/Source/testing/win64/
	@cp *.dll ${HOME}/Source/testing/win64/ 1>/dev/null 2>/dev/null ||:
	@cp *.exe ${HOME}/Source/testing/win64/ 1>/dev/null 2>/dev/null ||:

# --------------------------------------------------------------------------------------------------

sizes:
	@du -b ${ALLFILES} 2>/dev/null ||:

# --------------------------------------------------------------------------------------------------

clean:
	@echo "Cleaning files" ||:
	@rm -f ${ALLFILES} 2>/dev/null ||:

veryclean: clean
	@mv README.txt README.txt.000 2>/dev/null ||:
	@rm -f *.log *.gol *.run *.running *.tmp *.dat *.raw *.txt ||:
	@rm -f *.LOG *.GOL *.RUN *.RUNNING *.TMP *.DAT *.RAW *.TXT ||:
	@mv README.txt.000 README.txt 2>/dev/null ||:

# --------------------------------------------------------------------------------------------------
