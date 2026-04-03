# SPDX-FileCopyrightText: 2026 Alper Çelik <alper@alper-celik.dev>
#
# SPDX-License-Identifier: Apache-2.0 OR MIT

find_package(PkgConfig REQUIRED)
pkg_check_modules(ATSPI2 REQUIRED IMPORTED_TARGET atspi-2)

add_library(atspi-2::atspi-2 ALIAS PkgConfig::ATSPI2)
