cmake_minimum_required(VERSION 2.6)

project(representations)

set(SOURCES
    src/names.c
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
	include/representations/register.h
	include/representations/representation.h
	include/representations/robot_fpga_memory_map.h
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

add_library(${PROJECT_NAME} SHARED ${SOURCES})

install(TARGETS ${PROJECT_NAME}
    ARCHIVE DESTINATION ${PROJECT_NAME}/lib
    LIBRARY DESTINATION ${PROJECT_NAME}/lib
)

#compile a generator-program on
#the build-host (using the native compiler 'cc').
add_custom_command(OUTPUT id.h
  COMMAND cc -o generate-c-header-id -I${CMAKE_CURRENT_SOURCE_DIR}/include ${CMAKE_CURRENT_SOURCE_DIR}/src/generate-c-header-id.c ${CMAKE_CURRENT_SOURCE_DIR}/src/names.c
  COMMAND ./generate-c-header-id > id.h
  MAIN_DEPENDENCY src/generate-c-header-id.c
  DEPENDS src/names.c
)

add_custom_target(create_id_header DEPENDS id.h)
add_dependencies(${PROJECT_NAME} create_id_header)

install(FILES ${HEADERS} DESTINATION ${PROJECT_NAME}/include/representations)
install(FILES ${CMAKE_BINARY_DIR}/id.h DESTINATION ${PROJECT_NAME}/include/representations)

configure_file(representations.pc.in representations.pc @ONLY)
install(FILES ${CMAKE_BINARY_DIR}/representations.pc DESTINATION pkgconfig)
