cmake_minimum_required(VERSION 3.16)
project(GravitySimulator)

set(CMAKE_CXX_STANDARD 20)

# Find SFML package
find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(GravitySimulator main.cpp)

target_link_libraries(GravitySimulator PRIVATE sfml-graphics sfml-window sfml-system)
