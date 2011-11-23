cmake_minimum_required(VERSION 2.6)

project(representations)

set(SOURCES
    src/names.c
    getsize.c
)

set(HEADERS
	include/representations/acceleration.h
	include/representations/angular_offset_request.h
	include/representations/bldc_joint_telemetry.h
	include/representations/cam_tcm8230md.h
	include/representations/commands.h
	include/representations/debug_message.h
	include/representations/distance_si1120.h
	include/representations/dms_board_config.h
	include/representations/dms_dac_values.h
	include/representations/dms_raw.h
	include/representations/force_torque.h
	include/representations/joint_angles.h
	include/representations/leg_position.h
	include/representations/memory.h
	include/representations/names.h
	include/representations/ping.h
	include/representations/pose.h
	include/representations/register.h
	include/representations/representation.h
	include/representations/robot_fpga_memory_map.h
	include/representations/relay_board_msg_design.h
	include/representations/sensor_array.h
	include/representations/servospine.h
	include/representations/sheet_metal_hand.h
	include/representations/telemetry_values.h
	include/representations/temperature.h
	include/representations/testleg_angles.h
	include/representations/thermometer_ds18b20.h
	include/representations/timestamp.h
	include/representations/walking.h
)

include_directories(include)
# this is dirty, because generate-getsize get the "include/repre...h" path, which is not reachable normally...
include_directories(${CMAKE_CURRENT_SOURCE_DIR})

# define shared lib
add_library(${PROJECT_NAME}_shared SHARED ${SOURCES})
set_target_properties(${PROJECT_NAME}_shared PROPERTIES OUTPUT_NAME ${PROJECT_NAME})

# define static lib
add_library(${PROJECT_NAME}_static STATIC ${SOURCES})
set_target_properties(${PROJECT_NAME}_static PROPERTIES OUTPUT_NAME ${PROJECT_NAME})

install(TARGETS ${PROJECT_NAME}_shared ${PROJECT_NAME}_static
    ARCHIVE DESTINATION ${PROJECT_NAME}/lib
    LIBRARY DESTINATION ${PROJECT_NAME}/lib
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
add_custom_target(create_getsize DEPENDS getsize.c)
add_dependencies(${PROJECT_NAME}_shared create_id_header create_getsize)
add_dependencies(${PROJECT_NAME}_static create_id_header create_getsize)

install(FILES ${HEADERS} DESTINATION ${PROJECT_NAME}/include/representations)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/id.h DESTINATION ${PROJECT_NAME}/include/representations)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/${PROJECT_NAME}.pc.in ${PROJECT_NAME}.pc @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.pc DESTINATION pkgconfig)

configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Find${PROJECT_NAME}.cmake.in Find${PROJECT_NAME}.cmake @ONLY)
install(FILES ${CMAKE_CURRENT_BINARY_DIR}/Find${PROJECT_NAME}.cmake DESTINATION CMake-Modules)
