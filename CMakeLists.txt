cmake_minimum_required(VERSION 2.6)

project(representations)

include_directories(include)

add_subdirectory(src)

# pkg-config, to be installed:
configure_file(${PROJECT_NAME}.pc.in ${PROJECT_NAME}.pc @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.pc DESTINATION lib/pkgconfig)
# pkg-config for use inside our buildtree
configure_file(${PROJECT_NAME}-uninstalled.pc.in ${PROJECT_NAME}-uninstalled.pc @ONLY)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Find${PROJECT_NAME}.cmake.in Find${PROJECT_NAME}.cmake @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/Find${PROJECT_NAME}.cmake DESTINATION CMake-Modules)
