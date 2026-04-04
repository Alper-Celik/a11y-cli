# SPDX-FileCopyrightText: 2026 Alper Çelik <alper@alper-celik.dev>
#
# SPDX-License-Identifier: Apache-2.0 OR MIT

cmake_minimum_required(VERSION 4.0.0)

set(CMAKE_CXX_STANDARD 26)
set(CXX_STANDARD_REQUIRED ON)

project(
  "a11y-cli"
  VERSION 0.0.0
  LANGUAGES CXX)

option(enable_tests "enable building of tests" ON)
list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/src/cmake)
list(PREPEND CMAKE_PREFIX_PATH ${CMAKE_CURRENT_SOURCE_DIR}/src/cmake)

find_package(Microsoft.GSL CONFIG REQUIRED)
find_package(magic_enum CONFIG REQUIRED)
find_package(CLI11 CONFIG REQUIRED)
find_package(nlohmann_json 3.12.0 REQUIRED)
find_package(Atspi-2 CONFIG REQUIRED)
find_package(Gobject-2 CONFIG REQUIRED)
find_package(sdbus-c++ REQUIRED)

if(enable_tests)
  include(CTest)

  find_package(Catch2 3 REQUIRED)
  include(Catch)
endif()

add_subdirectory(src)
