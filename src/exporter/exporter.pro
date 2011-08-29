TEMPLATE = app
TARGET = exporter

MACHINE = $$system($$QMAKE_CC -dumpmachine)

OBJECTS_DIR = ../../build/$$MACHINE
MOC_DIR = $$OBJECTS_DIR
UI_DIR = $$OBJECTS_DIR
RCC_DIR = $$OBJECTS_DIR
DESTDIR = $$OBJECTS_DIR

QMAKE_CLEAN += $${DESTDIR}/$${TARGET}

INCLUDEPATH += ../../../../lib/NDLCom/include \
               ../../../../lib/protocol/include \
               ../../../../lib/representations/include \
			   ../../../../lib/protolog/include \

LIBS += -L../../../../lib/NDLCom/lib/$$MACHINE -lNDLCom \
        -L../../../../lib/protocol/lib/$$MACHINE -lprotocol \
        -L../../../../lib/representations/lib/$$MACHINE -lrepresentations \
        -L../../../../lib/protolog/lib/$$MACHINE -lprotolog \
		-ldb_cxx

# linking depends on these library-files
POST_TARGETDEPS += \
    ../../../../lib/NDLCom/lib/$$MACHINE/libNDLCom.a \
    ../../../../lib/protocol/lib/$$MACHINE/libprotocol.a \
    ../../../../lib/protolog/lib/$$MACHINE/libprotolog.a \
    ../../../../lib/representations/lib/$$MACHINE/librepresentations.a \

CONFIG += debug console

HEADERS = exporter.h
SOURCES = exporter.cpp
