#!/bin/sh
#
# compile the parts of MyUtilities for microcontrollers with the cross compilers found in PATH
# (the compilers that are not found are skipped). Run from the top directory: sh test/embedded.sh
#
#   C   : Source/MyUtilities.c        (C90: -std=c90 -pedantic)
#   C++ : Source/Entity.cpp, test/embedded.cpp (Entity.hpp without the C++ library)
#
# The objects go to a new directory under ${TMPDIR:-/tmp}. Status 1 if an error or a warning
# came out.
#
OUT=$(mktemp -d "${TMPDIR:-/tmp}/myutil-embedded.XXXXXX") || exit 1
WARN="-Wall -Wextra -Werror"
status=0
found=0

check() {   # name cc c++ flags...
    name=$1; cc=$2; cxx=$3; shift 3
    if ! command -v "$cc" > /dev/null 2>&1 || ! command -v "$cxx" > /dev/null 2>&1; then
        echo "SKIP $name ($cc not found)"
        return
    fi
    found=1
    ok=1
    "$cc"  "$@" -std=c90 -pedantic $WARN -Os -I Include -c -o "$OUT/$name-MyUtilities.o" Source/MyUtilities.c || ok=0
    "$cxx" "$@" -std=gnu++17 $WARN -Os -fno-exceptions -fno-rtti -I Include -c -o "$OUT/$name-Entity.o" Source/Entity.cpp || ok=0
    "$cxx" "$@" -std=gnu++17 $WARN -Os -fno-exceptions -fno-rtti -I Include -c -o "$OUT/$name-embedded.o" test/embedded.cpp || ok=0
    if [ $ok = 1 ]; then echo "OK   $name"; else echo "NG   $name"; status=1; fi
}

check avr        avr-gcc           avr-g++           -mmcu=atmega328p
check cortex-m0  arm-none-eabi-gcc arm-none-eabi-g++ -mcpu=cortex-m0plus -mthumb
check cortex-m4  arm-none-eabi-gcc arm-none-eabi-g++ -mcpu=cortex-m4 -mthumb -mfloat-abi=hard -mfpu=fpv4-sp-d16
check cortex-m33 arm-none-eabi-gcc arm-none-eabi-g++ -mcpu=cortex-m33 -mthumb

[ $found = 1 ] || echo "no cross compiler found"
echo "objects: $OUT"
exit $status
