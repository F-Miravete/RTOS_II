cmake_minimum_required(VERSION 3.20)

project("RTOSII_TP1B" C CXX ASM)

include(cmake/st-project.cmake)

add_executable(${PROJECT_NAME})
add_st_target_properties(${PROJECT_NAME})