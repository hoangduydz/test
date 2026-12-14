cmake_minimum_required(VERSION 3.22)
project(kgc_mod LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(KGC_HOST_TESTS "Build only the pure-function tests for the host machine" OFF)

if(KGC_HOST_TESTS)
  add_executable(test_config tests/test_config.cpp src/ConfigParser.cpp)
  target_include_directories(test_config PRIVATE src)
  target_compile_options(test_config PRIVATE -Wall -Wextra -Wpedantic)
  enable_testing()
  add_test(NAME config COMMAND test_config)
  return()
endif()

# Android build: configure with the NDK toolchain file, ABI arm64-v8a, platform android-24.
if(NOT ANDROID)
  message(FATAL_ERROR "Use the Android NDK toolchain file, or -DKGC_HOST_TESTS=ON for the host tests.")
endif()

# zygisk.hpp is not bundled. Copy it from the zygisk-module-sample project (module/jni/zygisk.hpp).
if(NOT EXISTS "${CMAKE_SOURCE_DIR}/third_party/zygisk/zygisk.hpp")
  message(FATAL_ERROR "Missing third_party/zygisk/zygisk.hpp")
endif()

add_library(kgc_mod SHARED
  src/Module.cpp
  src/Controller.cpp
  src/Il2cppRuntime.cpp
  src/Memory.cpp
  src/ConfigParser.cpp)
target_include_directories(kgc_mod PRIVATE src third_party/zygisk)
target_compile_options(kgc_mod PRIVATE -Wall -Wextra -fvisibility=hidden)
target_link_libraries(kgc_mod PRIVATE log)
set_target_properties(kgc_mod PROPERTIES OUTPUT_NAME "kgc_mod")
