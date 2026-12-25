cmake_minimum_required(VERSION 3.20)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
    cmake_policy(SET CMP0141 NEW)
    set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<CXX_COMPILER_ID:MSVC>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project("vanilla-mappings" LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)
FetchContent_Declare(
    nlohmann_json
    URL https://github.com/nlohmann/json/releases/download/v3.11.3/json.tar.xz
    DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)
FetchContent_MakeAvailable(nlohmann_json)

find_package(Python3 COMPONENTS Interpreter REQUIRED)

set(VANILLA_DATA_DIR "${CMAKE_BINARY_DIR}/data")
set(VANILLA_GENERATED_DIR "${CMAKE_BINARY_DIR}/generated")
set(VANILLA_VERSIONS_FILE "${PROJECT_SOURCE_DIR}/../cli/data/versions.json")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS
    "${VANILLA_VERSIONS_FILE}"
    "${PROJECT_SOURCE_DIR}/scripts/generate_vanilla_data.py"
)
execute_process(
    COMMAND "${Python3_EXECUTABLE}"
        "${PROJECT_SOURCE_DIR}/scripts/generate_vanilla_data.py"
        --data-dir "${VANILLA_DATA_DIR}"
        --generated-dir "${VANILLA_GENERATED_DIR}"
        --versions-file "${VANILLA_VERSIONS_FILE}"
    TIMEOUT 180
    RESULT_VARIABLE VANILLA_DATA_RESULT
)
if(NOT VANILLA_DATA_RESULT EQUAL 0)
    message(FATAL_ERROR "generate_vanilla_data.py failed with exit code ${VANILLA_DATA_RESULT}")
endif()

add_subdirectory("src")

enable_testing()
add_subdirectory("tests")
