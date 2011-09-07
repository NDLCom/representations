
#defaults to native build
TARGET:=$(shell $(CC) -dumpmachine)

HOSTCC:=gcc
HOSTAR:=ar
HOST:=$(shell $(HOSTCC) -dumpmachine)
HOSTLIB:=lib/$(HOST)/librepresentations.a

HEADERS:=$(wildcard include/representations/*.h)

OBJS=build/${TARGET}/names.o build/${TARGET}/getsize.o

LIB=lib/$(TARGET)/librepresentations.a

INCLUDES += -Isrc -Iinclude 

REPRESENTATIONS_CFLAGS := -fPIC

EXPORT = lib/vhdl/names.vhd lib/matlab/RepresentationsNames.m

.PHONY: doc

all: lib/$(TARGET)/librepresentations.a include/representations/id.h $(EXPORT)

distclean:
clean:
	-rm -rf build
	-rm -rf lib
	-rm -f include/representations/id.h

doc:
	doxygen doc/Doxyfile

# if this Makefile was started as a crosscompiler, use recursion
# to build native lib.
ifneq ($(TARGET),$(HOST))
$(HOSTLIB):
	$(MAKE) CC=$(HOSTCC) CFLAGS="" AR=$(HOSTAR) $(HOSTLIB)
endif

# compile an export program using the library
build/$(HOST)/%: src/%.c $(HOSTLIB)
	@mkdir -p "build/${HSOT}"
	$(HOSTCC) -o $@ $(INCLUDES) $< -Llib/$(HOST) -lrepresentations
build/$(HOST)/generate-c-getsize: src/generate-c-getsize.c src/names.c
	@mkdir -p "build/${HOST}"
	$(HOSTCC) -o $@ $(INCLUDES) $< src/names.c
build/$(HOST)/generate-c-header-id: src/generate-c-header-id.c src/names.c
	@mkdir -p "build/${HOST}"
	$(HOSTCC) -o $@ $(INCLUDES) $< src/names.c

# run the generated export programs
lib/vhdl/names.vhd: build/$(HOST)/export-vhdl-names
	@mkdir -p lib/vhdl
	build/$(HOST)/export-vhdl-names > $@
lib/matlab/RepresentationsNames.m: build/$(HOST)/export-matlab-names
	@mkdir -p lib/matlab
	build/$(HOST)/export-matlab-names > $@

include/representations/id.h: build/$(HOST)/generate-c-header-id
	$< > $@

build/$(TARGET)/getsize.c: build/$(HOST)/generate-c-getsize $(HEADERS)
	$< $(addprefix representations/,$(notdir $(HEADERS))) > $@

build/$(TARGET)/getsize.o: build/$(TARGET)/getsize.c
	@mkdir -p "build/${TARGET}"
	$(CC) $(INCLUDES) ${CFLAGS} ${REPRESENTATIONS_CFLAGS} -c -o $@ $<

build/${TARGET}/%.o: src/%.c
	@mkdir -p "build/${TARGET}"
	$(CC) $(INCLUDES) ${CFLAGS} ${REPRESENTATIONS_CFLAGS} -c -o $@ $<

${LIB}: ${OBJS}
	@mkdir -p "lib/${TARGET}"
	${AR} rs $@ ${OBJS}

exporter: src/exporter/exporter.cpp src/exporter/exporter.h ${LIB}
	make -C ../protolog
	make -C ../NDLCom
	make -C ../protocol
	cd src/exporter && qmake-qt4 && make

exporterclean:
	make -C ../protolog clean
	make -C ../NDLCom clean
	make -C ../protocol clean
	cd src/exporter && make distclean
