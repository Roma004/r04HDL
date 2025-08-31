cmake_minimum_required(VERSION 3.10)

project(r04HDL VERSION 0.0.1 LANGUAGES CXX)
find_package(FLEX REQUIRED)
find_package(BISON REQUIRED)

add_definitions("-O3 -std=c++23")

include_directories(include)

include_directories(parser/r04HDL/include
                    parser/r04HDL/gen
                    parser/exec/include
                    parser/exec/gen)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON CACHE INTERNAL "")

option(DOXYGEN "create documentation" OFF)
option(TESTING "compile binaries for testing" OFF)

file(GLOB_RECURSE BACKEND_SRC_FILES "${PROJECT_SOURCE_DIR}/src/backend/*.cpp")
file(GLOB_RECURSE FRONTEND_SRC_FILES "${PROJECT_SOURCE_DIR}/src/frontend/*.cpp")
add_library(r04hdl-backend SHARED ${BACKEND_SRC_FILES})
add_library(r04hdl-frontend SHARED ${FRONTEND_SRC_FILES})

add_subdirectory(parser)

add_executable(hdlexec r04hdl-simulate.cpp)
target_link_libraries(hdlexec PRIVATE
                      r04hdl-backend
                      r04hdl-frontend
                      r04hdl-parser
                      exec-parser
                      readline)

# Get compile_commands.jons

set(cmp_cmd_file "compile_commands.json")
if (EXISTS ${CMAKE_CURRENT_BINARY_DIR}/${cmp_cmd_file})
    configure_file(${CMAKE_CURRENT_BINARY_DIR}/${cmp_cmd_file}
                   ${CMAKE_CURRENT_SOURCE_DIR}/${cmp_cmd_file}
                   COPYONLY)
endif()
