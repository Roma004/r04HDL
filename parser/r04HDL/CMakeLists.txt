cmake_minimum_required(VERSION 3.10)

project(r04HDL-parser LANGUAGES CXX)

find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)

set(HDL_PARSER_GEN_DIR "${PROJECT_SOURCE_DIR}/gen/parser/r04hdl")

set(lexer_src "${HDL_PARSER_GEN_DIR}/r04hdl_lexer.cpp")
set(bison_src "${HDL_PARSER_GEN_DIR}/r04hdl_parser.cpp")
file(GLOB_RECURSE PARSER_SRC_FILES "${PROJECT_SOURCE_DIR}/*.cpp")
bison_target(
    r04hdl-parser
    ${PROJECT_SOURCE_DIR}/r04hdl.y ${bison_src}
    DEFINES_FILE ${HDL_PARSER_GEN_DIR}/r04hdl_parser.hpp
    OPTIONS -Wcounterexamples
)
flex_target(
    r04hdl-lexer
    ${PROJECT_SOURCE_DIR}/r04hdl.l ${lexer_src}
    DEFINES_FILE ${HDL_PARSER_GEN_DIR}/r04hdl_lexer.hpp
)
add_flex_bison_dependency(r04hdl-lexer r04hdl-parser)

add_library(r04hdl-parser STATIC ${PARSER_SRC_FILES} ${lexer_src} ${bison_src})
target_include_directories(r04hdl-parser PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_include_directories(r04hdl-parser PRIVATE ${PROJECT_SOURCE_DIR}/gen)
