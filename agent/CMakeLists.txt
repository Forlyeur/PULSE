
cmake_minimum_required(VERSION 3.20)

project(PULSEAgent
    VERSION 0.1.0
    LANGUAGES CXX
)

include(CTest)
include(FetchContent)

# JSON dependency
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
)

FetchContent_MakeAvailable(nlohmann_json)

# Main agent executable
add_executable(pulse-agent
    main.cpp

    collectors/cpu_collector_factory.cpp
    collectors/memory_collector_factory.cpp
    collectors/disk_collector_factory.cpp
    collectors/network_collector_factory.cpp
    collectors/process_collector_factory.cpp
    collectors/metric_snapshot_collector.cpp
    collectors/json_serializer.cpp
)

if(WIN32)
    target_sources(pulse-agent PRIVATE
        platform/windows/windows_cpu_collector.cpp
        platform/windows/windows_memory_collector.cpp
        platform/windows/windows_disk_collector.cpp
        platform/windows/windows_network_collector.cpp
        platform/windows/windows_process_collector.cpp
    )
endif()

target_include_directories(pulse-agent PRIVATE
    include
    platform/windows
)

target_compile_features(pulse-agent PRIVATE cxx_std_20)

target_link_libraries(pulse-agent PRIVATE
    nlohmann_json::nlohmann_json
)

if(MSVC)
    target_compile_options(pulse-agent PRIVATE /W4 /permissive-)
else()
    target_compile_options(pulse-agent PRIVATE -Wall -Wextra -Wpedantic)
endif()

# Automated tests
if(BUILD_TESTING)

    # Metric calculation tests
    add_executable(pulse-agent-tests
        ../tests/agent/metric_calculations_tests.cpp
    )

    target_include_directories(pulse-agent-tests PRIVATE
        include
    )

    target_compile_features(pulse-agent-tests PRIVATE cxx_std_20)

    add_test(
        NAME pulse-agent-metric-tests
        COMMAND pulse-agent-tests
    )

    # JSON serialization tests
    add_executable(pulse-agent-json-tests
        ../tests/agent/json_serializer_tests.cpp
        collectors/json_serializer.cpp
    )

    target_include_directories(pulse-agent-json-tests PRIVATE
        include
    )

    target_compile_features(pulse-agent-json-tests PRIVATE cxx_std_20)

    target_link_libraries(pulse-agent-json-tests PRIVATE
        nlohmann_json::nlohmann_json
    )

    add_test(
        NAME pulse-agent-json-tests
        COMMAND pulse-agent-json-tests
    )

endif()
