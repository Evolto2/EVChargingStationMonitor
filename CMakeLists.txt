cmake_minimum_required(VERSION 3.20)

project(EVChargingStationMonitor
    VERSION 0.1.0
    DESCRIPTION "Electric vehicle charging station monitoring and fault analysis"
    LANGUAGES CXX
)

add_library(evcs_domain
    src/domain/charger.cpp
)

target_include_directories(evcs_domain
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_compile_features(evcs_domain PUBLIC cxx_std_17)

add_library(evcs_io
    src/io/charger_csv_reader.cpp
)

target_include_directories(evcs_io
    PUBLIC
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(evcs_io PUBLIC evcs_domain)
target_compile_features(evcs_io PUBLIC cxx_std_17)

add_executable(evcs_monitor
    app/main.cpp
)

target_link_libraries(evcs_monitor PRIVATE evcs_io)

if(MSVC)
    target_compile_options(evcs_domain PRIVATE /W4 /permissive-)
    target_compile_options(evcs_io PRIVATE /W4 /permissive-)
    target_compile_options(evcs_monitor PRIVATE /W4 /permissive-)
else()
    target_compile_options(evcs_domain PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(evcs_io PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(evcs_monitor PRIVATE -Wall -Wextra -Wpedantic)
endif()
