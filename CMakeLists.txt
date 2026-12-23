cmake_minimum_required(VERSION 3.16)
project(GeoCalc VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

set(GEO_COMPILE_WARNINGS -Wall -Wextra -Wpedantic -Wshadow -Wconversion)

# Core library containing data types, shape classes, and utilities
add_library(geo_lib STATIC
    src/core.cpp
    src/shapes/shape.cpp
    src/shapes/circle.cpp
    src/shapes/rectangle.cpp
    src/shapes/triangle.cpp
    src/utils.cpp
)

target_include_directories(geo_lib
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(geo_lib PRIVATE ${GEO_COMPILE_WARNINGS})

# Main application executable
add_executable(geo_app
    src/main.cpp
)

target_link_libraries(geo_app PRIVATE geo_lib)
target_compile_options(geo_app PRIVATE ${GEO_COMPILE_WARNINGS})

# Optional target to generate Doxygen documentation: cmake --build build --target docs
find_package(Doxygen QUIET)
if(DOXYGEN_FOUND)
    add_custom_target(docs
        COMMAND ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile
        WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
        COMMENT "Đang sinh tài liệu HTML bằng Doxygen..."
        VERBATIM
    )
endif()
