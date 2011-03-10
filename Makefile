
#defaults to native build
TARGET?=$(shell ${CC} -dumpmachine)

#i586-mingw32msvc, x86_64-linux-gnu, arm-linux-gnu, avr

OBJS=build/${TARGET}/names.o

LIB=lib/${TARGET}/librepresentations.a

.PHONY: doc

all: lib/${TARGET}/librepresentations.a

distclean:
clean:
	-rm ${OBJS}
	-rm lib/${TARGET}/librepresentations.a

doc:
	doxygen doc/Doxyfile

build/${TARGET}/%.o: src/%.c include/representations/*.h
	@mkdir -p "build/${TARGET}"
	${CC} ${CFLAGS} -Isrc -Iinclude -c -o "$@" "$<"

build/${TARGET}/%.o: src/%.cpp include/representations/*.h
	@mkdir -p "build/${TARGET}"
	${CXX} ${CFLAGS} -Isrc -Iinclude -c -o "$@" "$<"

${LIB}: ${OBJS}
	@mkdir -p "lib/${TARGET}"
	${AR} rs "$@" ${OBJS}
