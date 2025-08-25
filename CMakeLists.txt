# Specify the minimum version for CMake

cmake_minimum_required(VERSION 3.5)
set(CMAKE_BUILD_TYPE Debug)

add_compile_options(-Wall -Wextra -Wpedantic)
# Project's name

project(main)
# Set the output folder where your program will be created
set(CMAKE_BINARY_DIR ${CMAKE_SOURCE_DIR}/bin)
set(EXECUTABLE_OUTPUT_PATH ${CMAKE_BINARY_DIR})
set(LIBRARY_OUTPUT_PATH ${CMAKE_BINARY_DIR})

# The following folder will be included
include_directories("${PROJECT_SOURCE_DIR}/src")
include_directories("${PROJECT_SOURCE_DIR}/libs/SDL3-3.2.18/include")
include_directories("${PROJECT_SOURCE_DIR}/libs/SDL3_ttf-3.2.2/include")
include_directories("${PROJECT_SOURCE_DIR}/libs/SDL3_image-3.2.2/include")
include_directories("${PROJECT_SOURCE_DIR}/libs/curl/include")

link_directories("${PROJECT_SOURCE_DIR}/libs/SDL3-3.2.18/lib/x64")
link_directories("${PROJECT_SOURCE_DIR}/libs/SDL3_ttf-3.2.2/lib/x64")
link_directories("${PROJECT_SOURCE_DIR}/libs/SDL3_image-3.2.2/lib/x64")
link_directories("${PROJECT_SOURCE_DIR}/libs/curl/lib")

add_library(weatherlib 
    ${PROJECT_SOURCE_DIR}/src/weather.c 
    ${PROJECT_SOURCE_DIR}/src/weather.h  
    ${PROJECT_SOURCE_DIR}/src/jsonc.c 
    ${PROJECT_SOURCE_DIR}/src/jsonc.h
)

target_link_libraries(weatherlib curl)



add_executable(main 
    ${PROJECT_SOURCE_DIR}/src/main.c
)
target_link_options(main PRIVATE -mwindows)
# target_link_libraries(paint raylib winmm gdi32 WinTab32)
target_link_libraries(main SDL3 SDL3_ttf SDL3_image weatherlib ws2_32 wldap32 winmm crypt32)
