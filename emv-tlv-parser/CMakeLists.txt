cmake_minimum_required(VERSION 3.10)
project(emv_tlv_parser LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(emv_tlv_parser
    src/main.cpp
    src/tlv_parser.cpp
    src/emv_tags.cpp
)

add_executable(parser_tests
    tests/parser_tests.cpp
    src/tlv_parser.cpp
    src/emv_tags.cpp
)