{ pkgs, inputs, ... }:

let
  # nixGL supplies GPU drivers to Nix-built programs on non-NixOS Linux.
  nixGL = "github:nix-community/nixGL/4306ae1d15adf3d386f1462b330d4f2648404711";
  # Build it from the same nixpkgs as this shell, so the drivers match its glibc.
  nixpkgs = "github:cachix/devenv-nixpkgs/${inputs.nixpkgs.rev}";
in
{
  # https://devenv.sh/languages/
  languages.c.enable = true;

  # https://devenv.sh/packages/
  packages = [
    pkgs.pkg-config
    pkgs.sdl3
    pkgs.sdl3-ttf
  ];

  # https://devenv.sh/scripts/
  scripts.run-game.exec = ''
    set -e
    cd "$DEVENV_ROOT"
    bin="$DEVENV_STATE/bookmakers-apprentice"
    mkdir -p "$DEVENV_STATE"
    $CC src/*.c -o "$bin" $(pkg-config --cflags --libs sdl3 sdl3-ttf)

    # The game opens ../fonts/ relative to the working directory.
    cd src

    # NixOS and nix-system-graphics provide /run/opengl-driver.
    if [ "$(uname -s)" != Linux ] || [ -e /run/opengl-driver ]; then
      exec "$bin" "$@"
    fi
    exec nix run --impure ${nixGL} \
      --override-input nixpkgs ${nixpkgs} -- "$bin" "$@"
  '';
}
