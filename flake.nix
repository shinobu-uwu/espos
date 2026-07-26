{
  description = "Bare-metal ESP32-C3 OS build system";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = {
    self,
    nixpkgs,
    flake-utils,
  }:
    flake-utils.lib.eachDefaultSystem (system: let
      pkgs = import nixpkgs {inherit system;};

      # ESP32-C3 hardware specifics
      target = "riscv32-unknown-elf";
      arch = "rv32imc_zicsr";
      abi = "ilp32";
      commonFlags = "--target=${target} -march=${arch} -mabi=${abi} -ffreestanding -nostdlib -Iinclude -mno-relax";

      # Use unwrapped LLVM to avoid x86_64 host-wrapper interference
      llvmPkgs = pkgs.llvmPackages_18;

      firmware = pkgs.stdenv.mkDerivation {
        pname = "esp32-c3-firmware";
        version = "0.1.0";
        src = ./.;

        nativeBuildInputs = [
          llvmPkgs.clang-unwrapped
          llvmPkgs.lld
          pkgs.pkgsCross.riscv32-embedded.buildPackages.binutils
          pkgs.espflash
        ];

        buildPhase = ''
          export ESPFLASH_SKIP_UPDATE_CHECK=true

          # Define compiler flags for bare-metal RISC-V
          COMMON_FLAGS="${commonFlags}"

          echo "Building entry point..."
          clang $COMMON_FLAGS -c arch/riscv/boot/boot.S -o boot.o

          echo "Building kernel..."
          objects=(boot.o)
          while IFS= read -r c_file; do
            object_file="''${c_file//\//_}.o"
            clang $COMMON_FLAGS -O2 -c "$c_file" -o "$object_file"
            objects+=("$object_file")
          done < <(find kernel drivers lib -name '*.c' | sort)

          echo "Linking ELF..."
          ld.lld --no-relax -T arch/riscv/esp32c3/linker.ld "''${objects[@]}" -o firmware.elf

          echo "Generating ROM-loadable Espressif image..."
          espflash save-image --chip esp32c3 --ignore-app-descriptor firmware.elf firmware.bin
        '';

        installPhase = ''
          mkdir -p $out
          cp firmware.elf firmware.bin $out/
        '';
      };

      flash = pkgs.writeShellApplication {
        name = "flash-esp32-c3";
        runtimeInputs = [pkgs.espflash];
        text = ''
          export ESPFLASH_SKIP_UPDATE_CHECK=true
          exec espflash write-bin --chip esp32c3 "$@" 0x0 "${firmware}/firmware.bin" --monitor
        '';
      };

      compileCommands = pkgs.writeShellApplication {
        name = "generate-compile-commands";
        runtimeInputs = [
          pkgs.bear
          pkgs.coreutils
          pkgs.findutils
          llvmPkgs.clang-unwrapped
        ];
        text = ''
          tmp="$(mktemp -d)"
          trap 'rm -rf "$tmp"' EXIT
          export BEAR_BUILD_DIR="$tmp"

          rm -f compile_commands.json
          bear --output compile_commands.json -- bash -c "
            set -euo pipefail
            clang ${commonFlags} -c arch/riscv/boot/boot.S -o \"$BEAR_BUILD_DIR/boot.o\"
            while IFS= read -r c_file; do
              object_file=\"\$BEAR_BUILD_DIR/\''${c_file//\//_}.o\"
              clang ${commonFlags} -O2 -c \"\$c_file\" -o \"\$object_file\"
            done < <(find kernel drivers lib -name '*.c' | sort)
          "
        '';
      };
    in {
      packages.default = firmware;

      apps.default = flake-utils.lib.mkApp {
        drv = flash;
      };

      apps.compile-commands = flake-utils.lib.mkApp {
        drv = compileCommands;
      };

      devShells.default = pkgs.mkShell {
        # Provide the same clean toolchain for manual development
        buildInputs = [
          llvmPkgs.clang-unwrapped
          llvmPkgs.clang-tools
          llvmPkgs.lld
          pkgs.pkgsCross.riscv32-embedded.buildPackages.binutils
          pkgs.bear
          pkgs.espflash
          pkgs.openocd
        ];

        shellHook = ''
          export CC=clang
          export LD=ld.lld
          export CLANGD_FLAGS="--compile-commands-dir=$PWD"
          export OPENOCD_SCRIPTS="${pkgs.openocd}/share/openocd/scripts"
          echo "--- ESP32-C3 Bare Metal Environment ---"
          echo "Arch: ${arch} | ABI: ${abi}"
          echo "Use 'nix build' to generate firmware.bin"
          echo "Use 'nix run' to flash firmware.bin at ESP32-C3 ROM boot offset 0x0"
          echo "Use 'nix run .#compile-commands' to regenerate compile_commands.json"
        '';
      };
    });
}
