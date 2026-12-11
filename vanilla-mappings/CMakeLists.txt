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

add_library(vanilla-mappings-lib STATIC
    src/Data/MinecraftBlocks.cpp
    src/BlockTypeConverters/BaseClass.cpp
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
