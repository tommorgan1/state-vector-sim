cmake_minimum_required(VERSION 3.16)
project(state_vector_sim CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON) # used by clang-tidy

option(QSIM_BUILD_TESTS "Build unit tests" ON)

add_subdirectory(src)

if(QSIM_BUILD_TESTS)
  enable_testing()
  add_subdirectory(tests)
endif()
