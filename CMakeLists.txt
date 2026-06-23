cmake_minimum_required(VERSION 3.27)
project(raytracer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(SDL3_DIR "${CMAKE_SOURCE_DIR}/extern/SDL3-3.4.10")

add_executable(raytracer src/main.cpp src/CApp.cpp)

target_include_directories(raytracer PRIVATE
    ${CMAKE_SOURCE_DIR}/include
    ${SDL3_DIR}/include)

target_link_directories(raytracer PRIVATE ${SDL3_DIR}/lib)
target_link_libraries(raytracer SDL3)

if(WIN32)
    add_custom_command(TARGET raytracer POST_BUILD COMMAND
        ${CMAKE_COMMAND} -E copy_if_different
        "${SDL3_DIR}/bin/SDL3.dll"
        "$<TARGET_FILE_DIR:raytracer>")
endif()

if(MINGW)
    target_link_options(raytracer PRIVATE -mconsole)
endif()

target_compile_options(raytracer PRIVATE -Wall -Wextra -Wshadow)
