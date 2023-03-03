#repreClient cpp
add_executable(repreClient repreClient.cpp)
target_link_libraries(repreClient
    ${PROJECT_NAME}
    ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES}
    )
install(TARGETS repreClient RUNTIME DESTINATION bin)

#repreClient c
add_executable(repreClient_c repreClient.c)
target_link_libraries(repreClient_c
    ${PROJECT_NAME}
    ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES}
    )

#NDLComPing cpp
add_executable(ndlcomPing ndlcomPing.cpp)
target_link_libraries(ndlcomPing
    ${PROJECT_NAME}
    ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES}
    )

if(BUILD_VALUE_WATCHER)
    # INFO: requires to install boost package: sudo apt install libboost-thread-dev
    #set(CMAKE_FIND_LIBRARY_SUFFIXES ".a")
    #set(BUILD_SHARED_LIBS OFF)
    #set(CMAKE_EXE_LINKER_FLAGS "-static")
    find_package(Boost COMPONENTS thread REQUIRED)
    add_executable(valueWatcher valueWatcher.cpp)
    target_link_libraries(valueWatcher
        ${PROJECT_NAME}
        ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES}
        Boost::thread
        #    -static
        )
endif(BUILD_VALUE_WATCHER)

#registerQuery cpp
find_package(Threads)
add_executable(registerQuery registerQuery.cpp)
target_link_libraries(registerQuery
    ${PROJECT_NAME}
    ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES}
    # for static compilation use:
    # -static -pthread -Wl,--whole-archive -lpthread -Wl,--no-whole-archive 
    # @see https://stackoverflow.com/questions/9002264/starting-a-stdthread-with-static-linking-causes-segmentation-fault
    Threads::Threads
    )
