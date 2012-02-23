cmake_minimum_required(VERSION 2.6)

project(representations)

set(SOURCES
    src/names.c
    getsize.c
)

# we are lazy... adding new representations means changing the HEADERS variable. so we glob it
FILE(GLOB HEADERS ${CMAKE_CURRENT_SOURCE_DIR}/include/representations/*.h)

include_directories(include)
# this is dirty, because generate-getsize get the "include/repre...h" path, which is not reachable normally...
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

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
add_custom_command(OUTPUT getsize.c
  COMMAND cc -o generate-c-getsize -I${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src/generate-c-getsize.c ${CMAKE_CURRENT_SOURCE_DIR}/src/names.c
  COMMAND ./generate-c-getsize ${HEADERS} > getsize.c
  DEPENDS ${HEADERS} src/names.c src/generate-c-getsize.c
)

#compile a generator-program on
#the build-host (using the native compiler 'cc').
add_custom_command(OUTPUT id.h
  COMMAND cc -o generate-c-header-id -I${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src/generate-c-header-id.c ${CMAKE_CURRENT_SOURCE_DIR}/src/names.c
  COMMAND ./generate-c-header-id > id.h
  DEPENDS src/names.c src/generate-c-header-id.c
)

add_custom_target(create_id_header DEPENDS id.h)
add_custom_target(create_getsize DEPENDS getsize.c ${HEADERS})
add_dependencies(${PROJECT_NAME}_shared create_id_header create_getsize)
add_dependencies(${PROJECT_NAME}_static create_id_header create_getsize)

install(FILES ${HEADERS} DESTINATION include/representations)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/id.h DESTINATION include/representations)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/${PROJECT_NAME}.pc.in ${PROJECT_NAME}.pc @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.pc DESTINATION lib/pkgconfig)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Find${PROJECT_NAME}.cmake.in Find${PROJECT_NAME}.cmake @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/Find${PROJECT_NAME}.cmake DESTINATION CMake-Modules)
