# SPDX-FileCopyrightText: 2026 Alper Çelik <alper@alper-celik.dev>
#
# SPDX-License-Identifier: Apache-2.0 OR MIT

add_executable(a11y_cli main.cpp)

set_target_properties(a11y_cli PROPERTIES OUTPUT_NAME "a11y")

target_link_libraries(
  a11y_cli PRIVATE CLI11::CLI11 atspi-2::atspi-2 Microsoft.GSL::GSL
                   nlohmann_json::nlohmann_json magic_enum::magic_enum)
