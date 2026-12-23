cmake_minimum_required(VERSION 4.4)

project(cpp_playground)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(cpp_playground
  src/main.cpp
  src/domain/user/user.cpp
)

target_sources(cpp_playground
  PRIVATE
    FILE_SET CXX_MODULES
  FILES
    src/domain/user/user.cppm
)
