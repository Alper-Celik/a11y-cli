// SPDX-FileCopyrightText: 2026 Alper Çelik <alper@alper-celik.dev>
//
// SPDX-License-Identifier: Apache-2.0 OR MIT

#include <CLI/CLI.hpp>

#include "CLI/CLI.hpp"
#include "atspi-bus.hpp"

int main(int argc, char *argv[]) {
  CLI::App app{"a cli for interacting with a11y apis"};

  a11y::cli::atspi_bus::setup_subcommand(app);

  CLI11_PARSE(app, argc, argv)
}
