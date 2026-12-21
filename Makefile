#
# MyUtilities: the library (libUtilities.a), the test (tester.exe) and the documents
#
#   make          the test application (tester.exe), then ./tester.exe
#   make lib      libUtilities.a
#   make document doxygen (Documents/doxygen) and RDoc of the tools (Documents/rdoc)
#   make check-embedded  compile the library with avr-gcc and arm-none-eabi-gcc (test/embedded.sh)
#   make clean
#
# Include/   headers: MyUtilities.h (C), Entity.hpp (C++, C headers only), EntityPC.hpp (PC),
#            MyConsole.h (escape codes of a terminal)
# Source/    sources of the library
# tools/     code generators (DataRecord*.rb, DataRecord.sh: run with ekit; mkMaskTable.rb: Ruby)
# test/      test.cpp and its data (DataRecord.xlsx, ReDefine.h); embedded.sh / embedded.cpp
# Objects/   build outputs, also the code generated from test/DataRecord.xlsx
#
# EKIT       ekit (https://github.com/IgarashiShouji/emb-kit) for the code generators, e.g.
#            make EKIT=/path/to/ekit (default: ekit in PATH)
#
TARGET=tester.exe
CFLAGS=-g -ansi --input-charset=UTF-8 --exec-charset=UTF-8 -I ./ -I ./Include -pipe -O3 -march=native
CPPFLAGS=$(CFLAGS) -std=c++17
OBJ=Objects
EKIT?=ekit
export EKIT

ifdef CROSSDEV
CC=$(CROSSDEV)-gcc
CPP=$(CROSSDEV)-g++
AR=$(CROSSDEV)-ar
else
CC=gcc
CPP=g++
AR=ar
endif

.PHONY: all lib document clean check-embedded

all: $(TARGET)

lib: libUtilities.a

document: Documents/doxygen/index.html Documents/rdoc/index.html

check-embedded:
	sh test/embedded.sh

clean:
	rm -rf $(TARGET) libUtilities.a $(OBJ)

$(TARGET): test/test.cpp $(OBJ)/DataRecord.o $(OBJ)/DataRecordRedef.o libUtilities.a
	$(CPP) $(CPPFLAGS) -I $(OBJ) -I test -o $@ $< $(OBJ)/DataRecord.o -L ./ -lUtilities

Documents/doxygen/index.html: Doxyfile Doxyfile.msys \
						Source/Entity.cpp Include/Entity.hpp Include/EntityPC.hpp \
						Source/MyUtilities.c Source/MyConsole.c Include/MyUtilities.h Include/MyConsole.h
	mkdir -p Documents/doxygen
	bash --norc doxygen.sh

Documents/rdoc/index.html: tools/*.rb
	rdoc -oDocuments/rdoc tools/*.rb

libUtilities.a: $(OBJ)/Entity.o $(OBJ)/MyUtilities.o $(OBJ)/MyConsole.o
	$(AR) rcs $@ $^

$(OBJ):
	mkdir -p $@

$(OBJ)/%.o: Source/%.cpp | $(OBJ)
	$(CPP) $(CPPFLAGS) -c -o $@ $<

$(OBJ)/%.o: Source/%.c | $(OBJ)
	$(CC) $(CFLAGS) -std=c99 -c -o $@ $<

$(OBJ)/Entity.o: Source/Entity.cpp Include/Entity.hpp Include/MyUtilities.h
$(OBJ)/MyUtilities.o: Source/MyUtilities.c Include/MyUtilities.h
$(OBJ)/MyConsole.o: Source/MyConsole.c Include/MyConsole.h

# the data records of the test, generated from test/DataRecord.xlsx with ekit
DR_TOOLS = tools/DataRecord.sh tools/DataRecord.rb tools/DataRecord-h.rb tools/DataRecord-c.rb tools/DataRecord-mkAlias.rb

$(OBJ)/DataRecord.hpp: test/DataRecord.xlsx $(DR_TOOLS) | $(OBJ)
	cd $(OBJ) && bash ../tools/DataRecord.sh hpp ../test/DataRecord.xlsx

$(OBJ)/DataRecord.cpp: test/DataRecord.xlsx $(DR_TOOLS) | $(OBJ)
	cd $(OBJ) && bash ../tools/DataRecord.sh cpp ../test/DataRecord.xlsx

$(OBJ)/DataRecord.o: $(OBJ)/DataRecord.cpp $(OBJ)/DataRecord.hpp
	$(CPP) $(CPPFLAGS) -I $(OBJ) -c -o $@ $<

$(OBJ)/DataRecordRedef.c: test/DataRecord.xlsx test/ReDefine.h $(OBJ)/DataRecord.hpp $(DR_TOOLS)
	cd $(OBJ) && bash ../tools/DataRecord.sh alias-hpp ../test/DataRecord.xlsx -I ../Include -I ../test

$(OBJ)/DataRecordRedef.o: $(OBJ)/DataRecordRedef.c
	$(CPP) $(CPPFLAGS) -I $(OBJ) -I test -c -o $@ $<
