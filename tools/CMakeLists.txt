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
