#! /bin/sh


SCRIPTPATH="$( cd "$(dirname "$0")" ; pwd -P )"
EXECUTE_PATH='/tmp/clang_format'
FILENAME='tex.clang-format'
TARGETNAME='.clang-format'

mkdir -p "${EXECUTE_PATH}"
cp -fp "${SCRIPTPATH}"/"${FILENAME}" "${EXECUTE_PATH}"/"${TARGETNAME}"
cd "${EXECUTE_PATH}"

clang-format '-style=file'
