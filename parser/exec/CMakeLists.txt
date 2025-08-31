cmake_minimum_required(VERSION 3.10)

project(exec-parser LANGUAGES CXX)

find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)

set(EXEC_PARSER_GEN_DIR "${PROJECT_SOURCE_DIR}/gen/parser/exec")

set(lexer_src "${EXEC_PARSER_GEN_DIR}/exec_lexer.cpp")
set(bison_src "${EXEC_PARSER_GEN_DIR}/exec_parser.cpp")
file(GLOB_RECURSE PARSER_SRC_FILES "${PROJECT_SOURCE_DIR}/*.cpp")
bison_target(
    exec-parser
    ${PROJECT_SOURCE_DIR}/exec.y ${bison_src}
    DEFINES_FILE ${EXEC_PARSER_GEN_DIR}/exec_parser.hpp
    OPTIONS -Wcounterexamples
)
flex_target(
    exec-lexer
    ${PROJECT_SOURCE_DIR}/exec.l ${lexer_src}
    DEFINES_FILE ${EXEC_PARSER_GEN_DIR}/exec_lexer.hpp
)
add_flex_bison_dependency(exec-lexer exec-parser)

add_library(exec-parser STATIC ${PARSER_SRC_FILES} ${lexer_src} ${bison_src})
target_include_directories(exec-parser PRIVATE ${PROJECT_SOURCE_DIR}/include)
target_include_directories(exec-parser PRIVATE ${PROJECT_SOURCE_DIR}/gen)
