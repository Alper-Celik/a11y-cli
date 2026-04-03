# SPDX-FileCopyrightText: 2026 Alper Çelik <alper@alper-celik.dev>
#
# SPDX-License-Identifier: Apache-2.0 OR MIT

{
  description = "a11y-cli a cli for accessibility apis mostly at-spi2";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs?ref=nixos-unstable";
    flake-parts.url = "github:hercules-ci/flake-parts";
    git-hooks.url = "github:cachix/git-hooks.nix";
  };

  outputs =
    {
      self,
      nixpkgs,
      flake-parts,
      ...
    }@inputs:
    flake-parts.lib.mkFlake { inherit inputs; } (
      top@{
        config,
        withSystem,
        moduleWithSystem,
        ...
      }:
      {

        systems = [
          "x86_64-linux"
          "aarch64-linux"
          "riscv64-linux"
        ];

        perSystem =
          {
            config,
            pkgs,
            system,
            ...
          }:
          {

            formatter =
              let
                pkgs = nixpkgs.legacyPackages.${system};
                config = self.checks.${system}.pre-commit-check.config;
                inherit (config) package configFile;
                script = ''
                  ${pkgs.lib.getExe package} run --all-files --config ${configFile}
                '';
              in
              pkgs.writeShellScriptBin "pre-commit-run" script;

            checks = {
              pre-commit-check = inputs.git-hooks.lib.${system}.run {
                src = self;
                hooks = {
                  nixfmt-rfc-style.enable = true;
                  cmake-format.enable = true;
                  clang-format.enable = true;
                };
              };
            };

            devShells = {
              default =
                let
                  inherit (self.checks.${system}.pre-commit-check) shellHook enabledPackages;
                in
                (pkgs.callPackage ./default.nix {
                  src = self;
                }).overrideAttrs
                  (oldAttrs: {
                    buildInputs = enabledPackages ++ oldAttrs.buildInputs;
                    inherit shellHook;
                  });
            };
          };
      }
    );
}
