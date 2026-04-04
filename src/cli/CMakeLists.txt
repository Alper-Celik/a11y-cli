# SPDX-FileCopyrightText: 2026 Alper Çelik <alper@alper-celik.dev>
#
# SPDX-License-Identifier: Apache-2.0 OR MIT

file(GLOB sources CONFIGURE_DEPENDS "*.cpp")

add_executable(a11y ${sources})

set_target_properties(a11y PROPERTIES OUTPUT_NAME "a11y")

target_include_directories(a11y PUBLIC ./include)

target_link_libraries(
  a11y PRIVATE CLI11::CLI11 Microsoft.GSL::GSL SDBusCpp::sdbus-c++
               nlohmann_json::nlohmann_json magic_enum::magic_enum)
