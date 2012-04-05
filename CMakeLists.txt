cmake_minimum_required(VERSION 2.6)

project(representations)

set(SOURCES
    src/names.c
    getsize.c
)

# we are lazy... adding new representations would mean changing the HEADERS
# variable in this file. so we glob it. but that needs a rerun of cmake, since
# it can't detect this.
FILE(GLOB HEADERS ${CMAKE_CURRENT_SOURCE_DIR}/include/representations/*.h)
# temporarily, aslong as there are two build-systems coexisting, we need to
# exclude this file explicitly. this can be removed when there is no normal
# Makefile involved anymore.
LIST(REMOVE_ITEM HEADERS ${CMAKE_CURRENT_SOURCE_DIR}/include/representations/id.h)

include_directories(include)

# define shared lib
add_library(${PROJECT_NAME}_shared SHARED ${SOURCES})
set_target_properties(${PROJECT_NAME}_shared PROPERTIES OUTPUT_NAME ${PROJECT_NAME})

# define static lib
add_library(${PROJECT_NAME}_static STATIC ${SOURCES})
set_target_properties(${PROJECT_NAME}_static PROPERTIES OUTPUT_NAME ${PROJECT_NAME})
set_target_properties(${PROJECT_NAME}_static PROPERTIES COMPILE_FLAGS "-fPIC")

install(TARGETS ${PROJECT_NAME}_shared ${PROJECT_NAME}_static
    ARCHIVE DESTINATION lib
    LIBRARY DESTINATION lib
)

#compile a generator-program on
#the build-host (using the native compiler 'cc').
add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/getsize.c
    COMMAND cc -o ${CMAKE_CURRENT_BINARY_DIR}/generate-c-getsize -I${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src/generate-c-getsize.c ${CMAKE_CURRENT_SOURCE_DIR}/src/names.c
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/generate-c-getsize ${HEADERS} > ${CMAKE_CURRENT_BINARY_DIR}/getsize.c || rm ${CMAKE_CURRENT_BINARY_DIR}/getsize.c
    DEPENDS ${HEADERS} ${CMAKE_CURRENT_SOURCE_DIR}/src/names.c ${CMAKE_CURRENT_SOURCE_DIR}/src/generate-c-getsize.c
)
add_custom_target(create_getsize DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/getsize.c ${CMAKE_CURRENT_BINARY_DIR}/include/representations/id.h ${HEADERS})

#compile a generator-program on
#the build-host (using the native compiler 'cc').
# we are putting the created files below the BINARY dir of cmake, _not_ into the normal file-tree!
add_custom_command(OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/include/representations/id.h
    COMMAND mkdir -p ${CMAKE_CURRENT_BINARY_DIR}/include/representations
    COMMAND cc -o ${CMAKE_CURRENT_BINARY_DIR}/generate-c-header-id -I${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src/generate-c-header-id.c ${CMAKE_CURRENT_SOURCE_DIR}/src/names.c
    COMMAND ${CMAKE_CURRENT_BINARY_DIR}/generate-c-header-id > ${CMAKE_CURRENT_BINARY_DIR}/include/representations/id.h || rm ${CMAKE_CURRENT_BINARY_DIR}/include/representations/id.h
    DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/src/names.c ${CMAKE_CURRENT_SOURCE_DIR}/src/generate-c-header-id.c
)
add_custom_target(create_id_header DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/include/representations/id.h)

add_dependencies(${PROJECT_NAME}_shared create_id_header create_getsize)
add_dependencies(${PROJECT_NAME}_static create_id_header create_getsize)

install(FILES ${HEADERS} DESTINATION include/representations)
# the id.h get create below the BINARY dir of cmake, and is merged with the other files into one dir during install
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/include/representations/id.h DESTINATION include/representations)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/${PROJECT_NAME}.pc.in ${PROJECT_NAME}.pc @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.pc DESTINATION lib/pkgconfig)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Find${PROJECT_NAME}.cmake.in Find${PROJECT_NAME}.cmake @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/Find${PROJECT_NAME}.cmake DESTINATION CMake-Modules)
