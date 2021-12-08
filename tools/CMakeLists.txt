#repreClient cpp
add_executable(repreClient repreClient.cpp)
target_link_libraries(repreClient
    ${PROJECT_NAME}
    ndlcom::ndlcom
    )
install(TARGETS repreClient RUNTIME DESTINATION bin)

#repreClient c
add_executable(repreClient_c repreClient.c)
target_link_libraries(repreClient_c
    ${PROJECT_NAME}
    ndlcom::ndlcom
    )

#NDLComPing cpp
add_executable(ndlcomPing ndlcomPing.cpp)
target_link_libraries(ndlcomPing
    ${PROJECT_NAME}
    ndlcom::ndlcom
    )

#cuttlefish CPMB watcher cpp

#set(CMAKE_FIND_LIBRARY_SUFFIXES ".a")
#set(BUILD_SHARED_LIBS OFF)
#set(CMAKE_EXE_LINKER_FLAGS "-static")
find_package(Boost COMPONENTS thread REQUIRED)

add_executable(valueWatcher valueWatcher.cpp)
target_link_libraries(valueWatcher
    ${PROJECT_NAME}
    ndlcom::ndlcom
    Boost::thread
    #    -static
    )
