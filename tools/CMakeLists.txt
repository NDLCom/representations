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
install(TARGETS ndlcomPing RUNTIME DESTINATION bin)

add_executable(registerWrite registerWrite.cpp)
target_link_libraries(registerWrite
    ${PROJECT_NAME}
    ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES}
)
install(TARGETS registerWrite RUNTIME DESTINATION bin)

#valueWatcher cpp
find_package(Threads REQUIRED)
add_executable(valueWatcher valueWatcher.cpp)
target_link_libraries(valueWatcher
    ${PROJECT_NAME}
    ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES}
    # for static compilation use:
    # -static -pthread -Wl,--whole-archive -lpthread -Wl,--no-whole-archive 
    # @see https://stackoverflow.com/questions/9002264/starting-a-stdthread-with-static-linking-causes-segmentation-fault
    Threads::Threads
    )
install(TARGETS valueWatcher RUNTIME DESTINATION bin)

#registerQuery cpp
find_package(Threads REQUIRED)
add_executable(registerQuery registerQuery.cpp)
target_link_libraries(registerQuery
    ${PROJECT_NAME}
    ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES}
    # for static compilation use:
    # -static -pthread -Wl,--whole-archive -lpthread -Wl,--no-whole-archive 
    # @see https://stackoverflow.com/questions/9002264/starting-a-stdthread-with-static-linking-causes-segmentation-fault
    Threads::Threads
    )
install(TARGETS registerQuery RUNTIME DESTINATION bin)

#DebugMessageReader cpp
find_package(Threads REQUIRED)
add_executable(DebugMessageReader DebugMessageReader.cpp)
target_link_libraries(DebugMessageReader
    ${PROJECT_NAME}
    ${${PROJECT_NAME}_PKGCONFIG_LIBRARIES}
    # for static compilation use:
    # -static -pthread -Wl,--whole-archive -lpthread -Wl,--no-whole-archive 
    # @see https://stackoverflow.com/questions/9002264/starting-a-stdthread-with-static-linking-causes-segmentation-fault
    Threads::Threads
    )
install(TARGETS DebugMessageReader RUNTIME DESTINATION bin)
