file(GLOB CONVERTER_SOURCES CONFIGURE_DEPENDS "BlockTypeConverters/*.cpp")

add_library(vanilla-mappings-lib STATIC
    Data/MinecraftBlocks.cpp
    Data/JavaBlockTypes.cpp
    ${CONVERTER_SOURCES}
)
target_precompile_headers(vanilla-mappings-lib PRIVATE
    Data/VanillaData.h
)
target_include_directories(vanilla-mappings-lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}
)
target_link_libraries(vanilla-mappings-lib PUBLIC
    nlohmann_json::nlohmann_json
)
target_compile_definitions(vanilla-mappings-lib PUBLIC
    VANILLA_MAPPINGS_DIR="${PROJECT_SOURCE_DIR}"
)

add_executable(vanilla-mappings
    main.cpp
)
set_target_properties(vanilla-mappings PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}"
)
target_link_libraries(vanilla-mappings PRIVATE
    vanilla-mappings-lib
)
