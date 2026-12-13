cmake_minimum_required(VERSION 3.25)
project(NumberManager VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    # Strict conformance and warnings-as-errors keep the code base honest.
    add_compile_options(/W4 /WX /permissive- /utf-8 /EHsc)
endif()
