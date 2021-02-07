# Cpp Course
We aim to describe C++ in an easily understandable way with short,
practical lessons and complete solutions to compare.

This course teaches C++20 features but requires only C++17.
It is structured into several parts; however, completing the first two parts
should be enough to acquire a reasonable understanding of the language
sufficient in day-to-day use.
One main design goal is to present some bigger exercises
(such as a Board game playing AI and a photorealistic path tracer)
which are split into smaller parts that mostly describe one language feature.


## Install:

1. Clone the repository
2. Install the packages listed below
3. Build a PDF from the latex sources by executing `make`

Building the PDF for the first time can take a while because `minted` has to generate a lot of cached files.
Building can be sped up (at the cost of an ugly result) by calling `make` with `FILE=cpptutorialdraft.tex`
or (at the additional cost of generating a PDF with unresolved references and without a glossary) by using `make draft`.


## Packages
Currently, only [arch-linux](https://archlinux.org/), [ubuntu](https://ubuntu.com/)
and [fedora](https://getfedora.org) are listed here,
but please add needed packages for other distributions or otherwise needed packages

### Known needed latex packages
#### arch

- texlive-core
- texlive-pictures
- latex-science
- minted

#### ubuntu

- texlive-base
- texlive-extra-utils
- texlive-lang-english
- texlive-math-extra
- latexmk
- texlive-science
- pygmentize

#### fedora

- texlive-base
- TODO: read docker image


### Known needed other packages
Compiler: [gcc](https://gcc.gnu.org/) or [clang++](https://clang.llvm.org/) are recommended here
#### arch
- gcc
- clang


### Optional dependencies
- The `gitdiff` option to `make` is intended for contributors. It requires [git-latexdiff](https://gitlab.com/git-latexdiff/git-latexdiff).
- The `format*` options to `make` are also intended for contributors and requires `clang-format`.


## TODO:
- Extend
- Find some bugs
- Test on more distributions

