
FILE ?=cpptutorial.tex
DRAFTFILE ?=cpptutorialdraft.tex
BUILDDIR ?=build
PDFNAME ?=cpptutorial.pdf
OLDGITVER ?= "HEAD"
NEWGITVER ?= "--"

TEMP_PDFFILE =${BUILDDIR}/${PDFNAME}
SET_MINTED_DIR =\\\def\\\cpptutorialmintedoutputdirectory{${BUILDDIR}}
LATEXARGS =pdflatex -shell-escape -file-line-error -jobname=cpptutorial -output-directory=${BUILDDIR} ${SET_MINTED_DIR} \\\input{${FILE}}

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
	@echo "${LATEXARGS}"
	time -f "Compilation took %e seconds" \
	latexmk -jobname="cpptutorial" -outdir="${BUILDDIR}" -pdflatex -pdflatex="${LATEXARGS}" ${FILE}
	@cp "${TEMP_PDFFILE}" .


draft: before_build
	time -f "Compilation took %e seconds" \
	pdflatex -jobname="cpptutorial" -output-directory="${BUILDDIR}" -shell-escape -interaction=batchmode ${SET_MINTED_DIR} \\pdfcompresslevel=0 \\pdfobjcompresslevel=0 \\input{${DRAFTFILE}}
	@cp "${TEMP_PDFFILE}" .


gitdiff:
	time -f "Creating diff took %e seconds" \
	git-latexdiff ${OLDGITVER} ${NEWGITVER} -v --main cpptutorial.tex -o cpptutorial.pdf --build-dir "${BUILDDIR}" --latexmk --latexpand --keep-comments --latexopt "-shell-escape -jobname=cpptutorial -output-directory=${BUILDDIR}"


format:
	./format-cleanup


.FORCE:


clean:
	find ${BUILDDIR}/* -type f ! -path '${BUILDDIR}/_minted-cpptutorial*' -exec rm -rf {} \;


clean_all:
	rm -rf ${BUILDDIR}
