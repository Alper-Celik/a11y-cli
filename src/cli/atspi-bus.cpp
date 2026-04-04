// SPDX-FileCopyrightText: 2026 Alper Çelik <alper@alper-celik.dev>
//
// SPDX-License-Identifier: Apache-2.0 OR MIT

#include <print>
#include <sdbus-c++/IConnection.h>
#include <sdbus-c++/IProxy.h>
#include <sdbus-c++/Types.h>
#include <sdbus-c++/sdbus-c++.h>
#include <string>

#include "atspi-bus.hpp"

namespace a11y::cli::atspi_bus {
void setup_subcommand(CLI::App &app) {
  auto sub = app.add_subcommand(
      "atspi-bus",
      "subcommands for interacting with org.a11y.bus in session bus");

  auto get_atspi_bus =
      sub->add_subcommand("get-atspi-bus", "get bus address of atspi");
  ;

  get_atspi_bus->callback(get_atspi_bus_impl);
}

void get_atspi_bus_impl() {
  auto a11y_proxy = sdbus::createProxy(sdbus::ServiceName{"org.a11y.Bus"},
                                       sdbus::ObjectPath{"/org/a11y/bus"});
  std::string reply;
  a11y_proxy->callMethod("GetAddress")
      .onInterface("org.a11y.Bus")
      .storeResultsTo(reply);

  std::println("{}", reply);
}
} // namespace a11y::cli::atspi_bus
