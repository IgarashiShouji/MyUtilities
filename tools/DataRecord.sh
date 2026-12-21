#! /bin/bash --norc
#
# source of the data records from an Excel sheet (.xlsx), written to the current directory
# with ekit (https://github.com/IgarashiShouji/emb-kit): EKIT=path of ekit (default: ekit in PATH)
#
#   DataRecord.sh MODE [XLSX [-I DIR...]]
#     MODE: h (DataRecord.h), hpp (DataRecord.hpp), c (DataRecord.c), cpp (DataRecord.cpp),
#           alias-hpp (DataRecordRedef.c: the IDs of ReDefine.h), all (hpp, cpp, alias-hpp)
#     XLSX: the sheet (default: DataRecord.xlsx)
#     -I  : include directories for alias-hpp (MyUtilities/Include, the directory of ReDefine.h)
#
# e.g. (in the build directory): bash ../tools/DataRecord.sh all ../test/DataRecord.xlsx -I ../Include -I ../test

TOOLS=$(cd "$(dirname "$0")" && pwd)
MODE=$1
XLS=${2:-DataRecord.xlsx}
EKIT=${EKIT:-ekit}
shift $(( $# < 2 ? $# : 2 ))
INCS="$*"

case "$MODE" in
  "h")
    {
      echo '#ifndef _DataRecord_h_'
      echo '#define _DataRecord_h_'
      echo ''
      "$EKIT" run "$TOOLS/DataRecord.rb,$TOOLS/DataRecord-h.rb" "$XLS"
      echo ''
      echo ''
      echo '#endif'
    } | sed 's/\r$//' > DataRecord.h
    ;;
  "hpp")
    {
      echo '#ifndef _DataRecord_hpp_'
      echo '#define _DataRecord_hpp_'
      echo ''
      echo '#include <cstdlib>'
      echo ''
      "$EKIT" run "$TOOLS/DataRecord.rb,$TOOLS/DataRecord-h.rb" "$XLS"
      echo ''
      echo ''
      echo '#endif'
    } | sed 's/\r$//' > DataRecord.hpp
    ;;
  "c")
    {
      echo '#include "DataRecord.h"'
      "$EKIT" run "$TOOLS/DataRecord.rb,$TOOLS/DataRecord-c.rb" "$XLS"
    } | sed 's/\r$//' > DataRecord.c
    ;;
  "cpp")
    {
      echo '#include "DataRecord.hpp"'
      "$EKIT" run "$TOOLS/DataRecord.rb,$TOOLS/DataRecord-c.rb" "$XLS"
    } | sed 's/\r$//' > DataRecord.cpp
    ;;
  "alias-hpp")
    {
      echo '#include "ReDefine.h"'
      echo '#include "DataRecord.hpp"'
      "$EKIT" run "$TOOLS/DataRecord.rb,$TOOLS/DataRecord-mkAlias.rb" make "$XLS"
    } | sed 's/\r$//' > DataRecordRedefMake.cpp
    g++ -g -I ./ $INCS -pipe -O0 -std=c++14 -o DataRecordRedef.exe DataRecordRedefMake.cpp
    {
      echo '#include "ReDefine.h"'
      echo '#include "DataRecord.hpp"'
      ./DataRecordRedef.exe| "$EKIT" run "$TOOLS/DataRecord.rb,$TOOLS/DataRecord-mkAlias.rb" split
    } | sed 's/\r$//' > DataRecordRedef.c
    ;;
  "all")
    "$0" hpp "$XLS" &
    "$0" cpp "$XLS" &
    wait
    "$0" alias-hpp "$XLS" $INCS
    ;;
  *)
    sed -n '3,12p' "$0"
    exit 1
    ;;
esac
