cmake_minimum_required(VERSION 4.0.0)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_FLAGS "-Wall")
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED True)
project(powman VERSION 0.1.0)

file(
        GLOB SOURCES "src/*.c"
)

add_executable(powman ${SOURCES})
target_link_libraries(powman efivar)

