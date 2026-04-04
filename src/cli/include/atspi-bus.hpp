// SPDX-FileCopyrightText: 2026 Alper Çelik <alper@alper-celik.dev>
//
// SPDX-License-Identifier: Apache-2.0 OR MIT

#pragma once

#include "CLI/CLI.hpp"
#include <CLI/CLI.hpp>

namespace a11y::cli::atspi_bus {
void setup_subcommand(CLI::App &app);

void get_atspi_bus_impl();
} // namespace a11y::cli::atspi_bus
