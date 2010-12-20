
#defaults to native build
TARGET?=$(shell gcc -dumpmachine)

#i586-mingw32msvc, x86_64-linux-gnu, arm-linux-gnu

OBJS=build/${TARGET}/representation_names.o

LIB=lib/${TARGET}/librepresentations.a

CXXFLAGS += -std=c++0x
CXXFLAGS += -Isrc -Iinclude 
CXXFLAGS += -g3

.PHONY: doc

all: lib/${TARGET}/librepresentations.a

clean:
	-rm ${OBJS}
	-rm lib/${TARGET}/librepresentations.a

doc:
	doxygen doc/Doxyfile

build/${TARGET}/%.o: src/%.cpp
	@mkdir -p "build/${TARGET}"
	${CXX} ${CXXFLAGS} -c -o "$@" "$<"

${LIB}: ${OBJS}
	@mkdir -p "lib/${TARGET}"
	${AR} rs "$@" ${OBJS}
