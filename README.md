# My Utilities C/C++

This is embedded  utilities for C/C++.<br>
Detail is see document of doxygen.

## Revision

The revision is `MAJOR.MINOR.PATCH`, in `Include/MyUtilities.h` (e.g. 0.01.00):

~~~c
#define MY_UTILITIES_REVISION       "0.01.00"
#define MY_UTILITIES_REVISION_NUM   100L        /* MAJOR * 10000 + MINOR * 100 + PATCH */
~~~

| Revision | Branch | Contents |
| --- | --- | --- |
| 0.01.xx | `R0.01.xx` | reorganisation into embedded and PC parts ([#2](https://github.com/IgarashiShouji/MyUtilities/issues/2)) |
| 1.00.00 | `master` | the first revision after the reorganisation |

- Each commit raises `PATCH` and has the issue number in its subject: `Rev0.01.01(#2): ...`.
- The commits before 0.01.00 have no revision.

## Basic Design

* File Dependence

![sample][1]

* Class list

| <center>Class Name</center> | <center>Description</center> |
|:---|:---|
| template<typename T> class ConstArray                  | adapter class of array of const attribute. |
| template<typename T1, typename T2> class ConstArrayMap | mapping of const array and array |
| template<typename T> class ConstArrayR                 | adapter class of reverse array of const attribute |
| template<typename T> class Compere                     | interface class of compare |
| class ConstCString : public Compere<const char *>      | C string adapter of const attribute |
| class CalcCRC16                                        | Calculate of crc16 |
| class DataRecord                                       | Data Item continar |
| class DataRecordStream                                 | data stream on data record |
| class OneShotTimerEventer (`EntityPC.hpp`)             | one shot timers on a thread (PC only) |

`Entity.hpp` uses only C headers (`stddef.h`, `string.h`), so a compiler for a microcontroller without the C++ library
(e.g. avr-gcc) can use it. The PC parts, which need the C++ library (threads, timers), are in `EntityPC.hpp`.
The escape codes of a terminal (`scrClear`, `fontRed`, ...) are in `MyConsole.h` / `MyConsole.c`, apart from the C library `MyUtilities.h`.

* C libiraris list

| <center>Function Name</center> | <center>Description</center> |
|:---|:---|
| getIndexArrayByte    | |
| getIndexArrayWord    | |
| getIndexArrayDWord   | |
| getIndexArrayCString | |
| getRangeOfListByte   | |
| copyBitByte          | |
| copyBitWord          | |
| copyBitDWord         | |
| copyByte             | |
| copyWord             | |
| copyDWord            | |
| SimpleAlloc_init     | |
| SimpleAlloc_new      | |
| RecCtrl_init         | |
| RecCtrl_dataSize     | |
| RecCtrl_copy         | |
| RecCtrl_get          | |

## Files

| Path | Contents |
| --- | --- |
| `Include/MyUtilities.h`, `Source/MyUtilities.c` | C library for microcontrollers (C90, `stdlib.h` and `string.h` only) |
| `Include/Entity.hpp`, `Source/Entity.cpp` | C++ classes for microcontrollers (C headers only, no C++ library) |
| `Include/EntityPC.hpp` | C++ classes for a PC (threads and timers of the C++ library) |
| `Include/MyConsole.h`, `Source/MyConsole.c` | escape codes of a terminal (PC) |
| `tools/` | code generators: `DataRecord.sh` and `DataRecord*.rb` (data records from an Excel sheet), `mkMaskTable.rb` |
| `test/` | `test.cpp` (the test application) and its data (`DataRecord.xls`, `ReDefine.h`); `embedded.sh`, `embedded.cpp` (compile check for microcontrollers) |
| `Objects/` | build outputs, also the code generated from `test/DataRecord.xls` (not in git) |

## Build

* Linux, MSYS2
~~~
 # make            # tester.exe (the test), then ./tester.exe
 # make lib        # libUtilities.a
 # make document   # Documents/doxygen, Documents/rdoc
~~~

* Microcontrollers: add the files to the project of the microcontroller (`Include/` in the include path).
  `make check-embedded` (`test/embedded.sh`) compiles `MyUtilities.c` (C90) and `Entity.cpp` / `Entity.hpp`
  (no C++ library, no exceptions) with the cross compilers found in `PATH`, with `-Wall -Wextra -Werror`:
  avr-gcc (ATmega328P), arm-none-eabi-gcc (Cortex-M0+, M4, M33). 78K0R is not checked yet.

* Data records from an Excel sheet (in the output directory):
~~~
 # bash ../tools/DataRecord.sh all ../test/DataRecord.xls -I ../Include -I ../test
~~~

## Environments

* doxygen
* plant uml
* gem
~~~
 # gem install spreadsheet
~~~

## Moved to emb-kit

`CppUtilities.hpp` (`ClsValue`, `BinaryControl`, `CppRegexp`) and the test application
`bin2format.cpp` were PC tools. They are in [emb-kit](https://github.com/IgarashiShouji/emb-kit)
(`ekit conv`, `ekit csv`, `ekit bin`, `ekit hex2bin`) and were removed from here in 0.01.01.

[1]:Documents/sample.svg
