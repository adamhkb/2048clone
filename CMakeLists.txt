cmake_minimum_required(VERSION 3.16)
project(2048clone LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(2048
  src/2048/main.cpp
  src/2048/Game.cpp
  src/2048/Input.cpp
  src/2048/Render.cpp
)
target_include_directories(2048 PRIVATE src)

add_executable(2048_tests
  src/2048/tests.cpp
  src/2048/Game.cpp
)
target_include_directories(2048_tests PRIVATE src)

