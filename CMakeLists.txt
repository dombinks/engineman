cmake_minimum_required(VERSION 4.1)
project(engineman)

set(CMAKE_CXX_STANDARD 14)

enable_testing()

find_package(spdlog REQUIRED)
find_package(Catch2 3 REQUIRED)

add_executable(engineman
        src/main.cpp
        src/fix/encoding/tagvalue/parser.cpp
        src/fix/encoding/tagvalue/encoder.cpp
        src/fix/encoding/tagvalue/validate.cpp
        tests/fix/encoding/tagvalue/parser.tests.cpp
        tests/fix/encoding/tagvalue/encoder.tests.cpp
        tests/fix/encoding/tagvalue/validate.tests.cpp
)

target_include_directories(engineman PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include/fix/encoding/tagvalue)

target_link_libraries(engineman PRIVATE spdlog::spdlog)
target_link_libraries(engineman PRIVATE Catch2::Catch2)

include(Catch)

catch_discover_tests(engineman)