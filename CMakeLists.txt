cmake_minimum_required(VERSION 4.4)

project({{ crate_name }}
  VERSION 0.1.0
  DESCRIPTION "{{ description }}"
  LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Always emit build/compile_commands.json for clangd / IDEs
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable({{ crate_name }}
  src/main.cpp
)
