file(GLOB ARES_TEST_SOURCES CONFIGURE_DEPENDS 
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.c"
    "${CMAKE_CURRENT_SOURCE_DIR}/*.cxx"
)

list(SORT ARES_TEST_SOURCES)

find_package(Threads REQUIRED)

set(ARES_TEST_OUTPUT_DIRECTORY "${PROJECT_SOURCE_DIR}/bin/tests")

foreach(TEST_SOURCE IN LISTS ARES_TEST_SOURCES)
    message(STATUS "================${TEST_SOURCE}")
    get_filename_component(TEST_NAME "${TEST_SOURCE}" NAME_WE)
    message(STATUS ">>>>>>>>>>>>>>>>${TEST_NAME}")

    if(TARGET "${TEST_NAME}")
        message(FATAL_ERROR "Cannot create test target '${TEST_NAME}' because a target with the same name already exists.")
    endif()

    add_executable("${TEST_NAME}" "${TEST_SOURCE}")

    # ares 的 PUBLIC 依赖会让测试同时继承头文件路径和 ares_options 的编译选项
    target_link_libraries("${TEST_NAME}" PRIVATE ares Threads::Threads)

    set_target_properties("${TEST_NAME}" PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY "${ARES_TEST_OUTPUT_DIRECTORY}"
    )

    # 多配置生成器默认会追加 Debug/Release 子目录，这里保持输出路径一直
    foreach(CONFIG IN LISTS CMAKE_CONFIGURATION_TYPES)
        string(TOUPPER "${CONFIG}" CONFIG_UPPER)
        set_target_properties("${TEST_NAME}" PROPERTIES
            RUNTIME_OUTPUT_DIRECTORY_${CONFIG_UPPER} "${ARES_TEST_OUTPUT_DIRECTORY}"
        )
    endforeach()
    
    add_test(NAME "${TEST_NAME}" COMMAND "${TEST_NAME}")
endforeach()

