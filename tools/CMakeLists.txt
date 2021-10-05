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
add_executable(cpmbWatcher cpmbWatcher.cpp)
target_link_libraries(cpmbWatcher
    ${PROJECT_NAME}
    ndlcom::ndlcom
    )
