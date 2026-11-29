cmake_minimum_required(VERSION 3.16)

project(XG-OperatorEditor VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Generate compile_commands.json so IDE/clangd can resolve includes.
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find the Qt Widgets library
find_package(Qt6 REQUIRED COMPONENTS Widgets)

qt_standard_project_setup()

add_subdirectory(src)
