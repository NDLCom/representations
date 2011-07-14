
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

EXPORT_NAMES_VHD = lib/vhdl/names.vhd

.PHONY: doc

all: lib/$(TARGET)/librepresentations.a $(EXPORT_NAMES_VHD)

distclean:
clean:
	-rm -rf build
	-rm -f lib/${TARGET}/librepresentations.a

doc:
	doxygen doc/Doxyfile

# if this Makefile was started as a crosscompiler, use recursion
# to build native lib.
ifneq ($(TARGET),$(HOST))
$(HOSTLIB):
	$(MAKE) CC=$(HOSTCC) CFLAGS="" AR=$(HOSTAR) $(HOSTLIB)
endif

# compile an export program using the library
build/$(HOST)/export-vhdl-names: src/export-vhdl-names.c $(HOSTLIB)
	@mkdir -p "build/${HOST}"
	$(HOSTCC) -o $@ $(INCLUDES) $< -Llib/$(HOST) -lrepresentations
build/$(HOST)/generate-c-getsize: src/generate-c-getsize.c src/names.c
	@mkdir -p "build/${HOST}"
	$(HOSTCC) -o $@ $(INCLUDES) $< src/names.c

# run the generated export program
$(EXPORT_NAMES_VHD): build/$(HOST)/export-vhdl-names
	@mkdir -p lib/vhdl
	build/$(HOST)/export-vhdl-names > $@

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
