cmake_minimum_required(VERSION 3.22)
project(hello-opengl
  VERSION "1.0.0"
  DESCRIPTION "Hello OpenGL with SDL3"
  LANGUAGES C)

# CMake includes and options
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_C_STANDARD 11)

# Third party dependencies
find_package(SDL3 REQUIRED CONFIG COMPONENTS SDL3)
add_subdirectory(vendor)

add_executable(hello-opengl)
target_sources(hello-opengl PRIVATE main.c)
target_link_libraries(hello-opengl PRIVATE SDL3 glad)
