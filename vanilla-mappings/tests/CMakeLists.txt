add_executable(vanilla-mappings-tests
    test_main.cpp
)
target_link_libraries(vanilla-mappings-tests PRIVATE
    vanilla-mappings-lib
)
add_test(NAME vanilla-mappings-tests COMMAND vanilla-mappings-tests)

find_package(Python3 COMPONENTS Interpreter REQUIRED)
set(COMPILE_FAIL_ARGS
    ${CMAKE_CURRENT_SOURCE_DIR}/run_compile_fail.py
    --compiler ${CMAKE_CXX_COMPILER}
    --include-dir ${PROJECT_SOURCE_DIR}/src
    --include-dir ${nlohmann_json_SOURCE_DIR}/include
    --test-dir ${CMAKE_CURRENT_SOURCE_DIR}/compile_fail
)
if(CMAKE_OSX_SYSROOT)
    list(APPEND COMPILE_FAIL_ARGS --sysroot "${CMAKE_OSX_SYSROOT}")
endif()
add_test(
    NAME compile-fail-tests
    COMMAND ${Python3_EXECUTABLE} ${COMPILE_FAIL_ARGS}
)
