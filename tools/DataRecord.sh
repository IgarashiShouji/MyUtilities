#! /bin/bash --norc
#
# source of the data records from an Excel sheet (.xls), written to the current directory
#
#   DataRecord.sh MODE [XLS [-I DIR...]]
#     MODE: h (DataRecord.h), hpp (DataRecord.hpp), c (DataRecord.c), cpp (DataRecord.cpp),
#           alias-hpp (DataRecordRedef.c: the IDs of ReDefine.h), all (hpp, cpp, alias-hpp)
#     XLS : the sheet (default: DataRecord.xls)
#     -I  : include directories for alias-hpp (MyUtilities/Include, the directory of ReDefine.h)
#
# e.g. (in the build directory): bash ../tools/DataRecord.sh all ../test/DataRecord.xls -I ../Include -I ../test

TOOLS=$(cd "$(dirname "$0")" && pwd)
MODE=$1
XLS=${2:-DataRecord.xls}
shift $(( $# < 2 ? $# : 2 ))
INCS="$*"

case "$MODE" in
  "h")
    {
      echo '#ifndef _DataRecord_h_'
      echo '#define _DataRecord_h_'
      echo ''
      ruby "$TOOLS/DataRecord-h.rb" "$XLS"
      echo ''
      echo ''
      echo '#endif'
    } | ruby -ne '$_.chop!(); puts $_' > DataRecord.h
    ;;
  "hpp")
    {
      echo '#ifndef _DataRecord_hpp_'
      echo '#define _DataRecord_hpp_'
      echo ''
      echo '#include <cstdlib>'
      echo ''
      ruby "$TOOLS/DataRecord-h.rb" "$XLS"
      echo ''
      echo ''
      echo '#endif'
    } | ruby -ne '$_.chop!(); puts $_' > DataRecord.hpp
    ;;
  "c")
    {
      echo '#include "DataRecord.h"'
      ruby "$TOOLS/DataRecord-c.rb" "$XLS"
    } | ruby -ne '$_.chop!(); puts $_' > DataRecord.c
    ;;
  "cpp")
    {
      echo '#include "DataRecord.hpp"'
      ruby "$TOOLS/DataRecord-c.rb" "$XLS"
    } | ruby -ne '$_.chop!(); puts $_' > DataRecord.cpp
    ;;
  "alias-hpp")
    {
      echo '#include "ReDefine.h"'
      echo '#include "DataRecord.hpp"'
      ruby "$TOOLS/DataRecord-mkAlias.rb" make "$XLS"
    } | ruby -ne '$_.chop!(); puts $_' > DataRecordRedefMake.cpp
    g++ -g -I ./ $INCS -pipe -O0 -std=c++14 -o DataRecordRedef.exe DataRecordRedefMake.cpp
    {
      echo '#include "ReDefine.h"'
      echo '#include "DataRecord.hpp"'
      ./DataRecordRedef.exe| ruby "$TOOLS/DataRecord-mkAlias.rb" split
    } | ruby -ne '$_.chop!(); puts $_' > DataRecordRedef.c
    ;;
  "all")
    "$0" hpp "$XLS" &
    "$0" cpp "$XLS" &
    wait
    "$0" alias-hpp "$XLS" $INCS
    ;;
  *)
    sed -n '3,11p' "$0"
    exit 1
    ;;
esac
