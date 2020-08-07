

add_executable(${PROJECT_NAME}-test
    main.c
    RegisterSupportTest.c
    HandlerTest.c
    RoutingTableHandlerTest.c
    RepresentationSupportTest.c
    DebugMessageTest.c
    TreeDetectionTest.c
    MemusageTest.c
    )

target_link_libraries(${PROJECT_NAME}-test
    ${PROJECT_NAME}
    ndlcom::ndlcom
    )
