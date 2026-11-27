cmake_minimum_required(VERSION 3.10)
project(raster_editor LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(raster_editor
        src/main.cpp
        src/editor.cpp
        src/image.cpp
        src/color.cpp
        src/ppm_file.cpp
        src/filter.cpp
        include/color.hpp
        include/editor.hpp
        include/filter.hpp
        include/image.hpp
        include/ppm_file.hpp
        include/analyze.hpp
        include/analyze.hpp
        src/analyze.cpp
)

target_include_directories(raster_editor PRIVATE include)

target_compile_options(raster_editor PRIVATE
        $<$<CXX_COMPILER_ID:GNU,Clang,AppleClang>:
        -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast
        >
        $<$<CXX_COMPILER_ID:MSVC>:
        /W4 /permissive-
        >
)