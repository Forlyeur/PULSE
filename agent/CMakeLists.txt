
cmake_minimum_required(VERSION 3.20)

project(PULSEAgent
    VERSION 0.1.0
    LANGUAGES CXX
)

add_executable(pulse-agent
    main.cpp
)

target_compile_features(pulse-agent PRIVATE cxx_std_20)

if(MSVC)
    target_compile_options(pulse-agent PRIVATE /W4 /permissive-)
else()
    target_compile_options(pulse-agent PRIVATE -Wall -Wextra -Wpedantic)
endif()
