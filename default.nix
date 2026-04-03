# SPDX-FileCopyrightText: 2026 Alper Çelik <alper@alper-celik.dev>
#
# SPDX-License-Identifier: Apache-2.0 OR MIT

{
  stdenv,
  cmake,
  # ninja,
  pkg-config,

  src,
  at-spi2-core,
  microsoft-gsl,
  nlohmann_json,
  cli11,
  magic-enum,
  catch2_3,
}:
stdenv.mkDerivation {
  src = src;
  pname = "a11y-cli";
  version = "0.0.0";
  nativeBuildInputs = [
    cmake
    # ninja
    pkg-config
  ];

  buildInputs = [
    microsoft-gsl
    at-spi2-core
    nlohmann_json
    cli11
    magic-enum
    catch2_3
  ];

}
