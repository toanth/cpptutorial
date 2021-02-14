
FILE ?=cpptutorial.tex
BUILDDIR ?= build
OLDGITVER ?= "HEAD"
NEWGITVER ?= "--"

TEMP_PDFFILE = ${BUILDDIR}/cpptutorial.pdf
SET_MINTED_DIR = \\\def\\\cpptutorialmintedoutputdirectory{${BUILDDIR}}
SET_DRAFT = \\def\\cpptutorialusedraft{draft}
LATEXARGS = "pdflatex -shell-escape -file-line-error -jobname=cpptutorial -output-directory=${BUILDDIR} ${SET_MINTED_DIR} \\\input{${FILE}}"
LATEXDRAFTARGS = -shell-escape -interaction=errorstopmode ${SET_DRAFT}

.PHONY: all clean clean_all rebuild cppcourse pdf draft before_build gitdiff format .FORCE


all: pdf

cppcourse.pdf: pdf

cppcourse: pdf


# Sometimes, changing Settings.sty does not take effect until a new pdf is created
rebuild:
	[ ! -e "${TEMP_PDFFILE}" ] || rm "${TEMP_PDFFILE}"
	make cppcourse


before_build: .FORCE
	@echo "Building PDF..."
	mkdir -p "${BUILDDIR}"
	#pdflatex can't create .aux files if the folder doesn't already exist
	find ./lecture -type d -exec mkdir -p "${BUILDDIR}"/{} \;


pdf: before_build
	time -f "Compilation took %e seconds" \
	latexmk -jobname="cpptutorial" -outdir="${BUILDDIR}" -pdflatex -pdflatex=${LATEXARGS} ${FILE}
	@cp "${TEMP_PDFFILE}" .


# Highlighting of overfull lines in draft mode is only approximate
# because draft mode also changes typesetting (most notably by disabling microtype)
draft: before_build
	# The aux file from a regular pdf build can cause pdflatex to hang, so this fixes the problem in a simple way
	[ ! -e ${BUILDDIR}/cpptutorial.aux ] || rm "${BUILDDIR}/cpptutorial.aux"
	time -f "Compilation took %e seconds" \
	pdflatex -jobname="cpptutorial" -output-directory="${BUILDDIR}" ${LATEXDRAFTARGS} ${SET_MINTED_DIR} \\pdfcompresslevel=0 \\pdfobjcompresslevel=0 \\input{${FILE}}
	@cp "${TEMP_PDFFILE}" .


gitdiff:
	time -f "Creating diff took %e seconds" \
	git-latexdiff ${OLDGITVER} ${NEWGITVER} --latexdiff-flatten --ignore-warnings --main ${FILE} --latexopt "-output-directory . ${LATEXDRAFTARGS} \\input{${FILE}}"


format:
	./format-cleanup


.FORCE:


clean:
	mkdir -p "${BUILDDIR}"
	find ${BUILDDIR}/ -type f ! -path '${BUILDDIR}/_minted-cpptutorial*' -exec rm -rf {} \;


clean_all:
	rm -rf ${BUILDDIR}
