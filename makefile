
BUILDDIR = "builddir"
PDFNAME = "cpptutorial.pdf"
TEMP_PDFFILE = "${BUILDDIR}/${PDFNAME}"


.PHONY: all clean clean_all rebuild cppcourse .FORCE


all: cppcourse

rebuild:
	[ ! -e "${TEMP_PDFFILE}" ] || rm "${BUILDDIR}/${PDFNAME}"
	make cppcourse

cppcourse.pdf: cppcourse

cppcourse: .FORCE
	./build # TODO: Remove build scripts, inline in makefile

cppcoursedraft: .FORCE
	./fast_build

.FORCE:

clean:
	find builddir/* -type f ! -path 'builddir/_minted-cpptutorial*' -exec rm -rf {} \;


clean_all:
	rm -rf builddir
