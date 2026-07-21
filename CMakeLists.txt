cmake_minimum_required(VERSION 3.20)

project(raycaster)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(raycaster main.cpp)

target_link_libraries(raycaster PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)
