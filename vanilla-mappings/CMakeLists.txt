cmake_minimum_required(VERSION 3.20)
project(vanilla-mappings LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(nlohmann_json)

file(GLOB CONVERTER_SOURCES CONFIGURE_DEPENDS "src/BlockTypeConverters/*.cpp")

add_library(vanilla-mappings-lib STATIC
    src/Data/MinecraftBlocks.cpp
    src/Data/JavaBlockTypes.cpp
    ${CONVERTER_SOURCES}
)
target_precompile_headers(vanilla-mappings-lib PRIVATE
    src/Data/VanillaData.h
)
target_include_directories(vanilla-mappings-lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/src
)
target_link_libraries(vanilla-mappings-lib PUBLIC
    nlohmann_json::nlohmann_json
)
target_compile_definitions(vanilla-mappings-lib PUBLIC
    VANILLA_MAPPINGS_DIR="${CMAKE_CURRENT_SOURCE_DIR}"
)

add_executable(vanilla-mappings
    src/main.cpp
)
target_link_libraries(vanilla-mappings PRIVATE
    vanilla-mappings-lib
)

enable_testing()

add_executable(vanilla-mappings-tests
    tests/test_main.cpp
)
target_link_libraries(vanilla-mappings-tests PRIVATE
    vanilla-mappings-lib
)
add_test(NAME vanilla-mappings-tests COMMAND vanilla-mappings-tests)

find_package(Python3 COMPONENTS Interpreter REQUIRED)
add_test(
    NAME compile-fail-tests
    COMMAND ${Python3_EXECUTABLE}
        ${CMAKE_CURRENT_SOURCE_DIR}/tests/run_compile_fail.py
        --compiler ${CMAKE_CXX_COMPILER}
        --include-dir ${CMAKE_CURRENT_SOURCE_DIR}/src
        --include-dir ${nlohmann_json_SOURCE_DIR}/include
        --test-dir ${CMAKE_CURRENT_SOURCE_DIR}/tests/compile_fail
)
