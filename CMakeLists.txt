cmake_minimum_required(VERSION 3.20)
project(public-demo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# ------------------------------------------------------
# Options
# ------------------------------------------------------
option(public-demo_BUILD_TESTS "Build tests" OFF)
option(public-demo_BUILD_EXAMPLES "Build examples" OFF)

# ------------------------------------------------------
# Library
# ------------------------------------------------------
add_library(public-demo INTERFACE)
add_library(public-demo::public-demo ALIAS public-demo)

target_include_directories(public-demo INTERFACE
  $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>
)

if (MSVC)
  target_compile_options(public-demo INTERFACE /W4 /permissive-)
else()
  target_compile_options(public-demo INTERFACE -Wall -Wextra -Wpedantic)
endif()

# ------------------------------------------------------
# Helpers
# ------------------------------------------------------
function(public-demo_add_example target file)
  add_executable(${target} ${file})
  target_link_libraries(${target} PRIVATE public-demo::public-demo)

  if (MSVC)
    target_compile_options(${target} PRIVATE /W4 /permissive-)
  else()
    target_compile_options(${target} PRIVATE -Wall -Wextra -Wpedantic)
  endif()
endfunction()

# ------------------------------------------------------
# Examples
# ------------------------------------------------------
if (public-demo_BUILD_EXAMPLES)
  if (EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/examples/CMakeLists.txt")
    add_subdirectory(examples)
  endif()
endif()

# ------------------------------------------------------
# Tests
# ------------------------------------------------------
if (public-demo_BUILD_TESTS)
  include(CTest)
  enable_testing()

  find_package(vix QUIET CONFIG)
  if (NOT vix_FOUND)
    find_package(Vix CONFIG REQUIRED)
  endif()

  add_executable(public-demo_test_basic tests/test_basic.cpp)
  target_link_libraries(public-demo_test_basic PRIVATE
    public-demo::public-demo
    vix::tests
  )

  if (MSVC)
    target_compile_options(public-demo_test_basic PRIVATE /W4 /permissive-)
  else()
    target_compile_options(public-demo_test_basic PRIVATE -Wall -Wextra -Wpedantic)
  endif()

  add_test(NAME public-demo.basic COMMAND public-demo_test_basic)
endif()
