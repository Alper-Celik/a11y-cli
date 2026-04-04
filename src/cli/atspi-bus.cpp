// SPDX-FileCopyrightText: 2026 Alper Çelik <alper@alper-celik.dev>
//
// SPDX-License-Identifier: Apache-2.0 OR MIT

#include <nlohmann/json.hpp>
#include <nlohmann/json_fwd.hpp>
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

  auto get_bus = sub->add_subcommand("get-bus", "get bus address of atspi");
  get_bus->callback(get_bus_impl);

  auto get_status =
      sub->add_subcommand("get-status", "get status of the a11y bus");
  get_status->callback(get_status_impl);
}

void get_bus_impl() {
  auto a11y_proxy = sdbus::createProxy(sdbus::ServiceName{"org.a11y.Bus"},
                                       sdbus::ObjectPath{"/org/a11y/bus"});
  std::string reply;
  a11y_proxy->callMethod("GetAddress")
      .onInterface("org.a11y.Bus")
      .storeResultsTo(reply);

  std::println("{}", reply);
}

void get_status_impl() {
  auto a11y_proxy = sdbus::createProxy(sdbus::ServiceName{"org.a11y.Bus"},
                                       sdbus::ObjectPath{"/org/a11y/bus"});
  auto status_interface = sdbus::InterfaceName{"org.a11y.Status"};

  auto ScreenReaderEnabled = a11y_proxy->getPropertyAsync("ScreenReaderEnabled")
                                 .onInterface(status_interface)
                                 .getResultAsFuture();
  auto IsEnabled = a11y_proxy->getPropertyAsync("IsEnabled")
                       .onInterface(status_interface)
                       .getResultAsFuture();

  nlohmann::json result = {
      {"IsEnabled", IsEnabled.get().get<bool>()},
      {"ScreenReaderEnabled", ScreenReaderEnabled.get().get<bool>()},
  };

  std::println("{}", result.dump(4));
}
} // namespace a11y::cli::atspi_bus
