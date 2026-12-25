{ pkgs, lib, ... }:

{
  # https://devenv.sh/languages/
  languages.c.enable = true;

  # https://devenv.sh/packages/
  packages = [
    pkgs.pkg-config
    pkgs.sdl3
    pkgs.sdl3-ttf
  ];

  # Render on the CPU through X11/XWayland. Nix-built programs cannot load the
  # GPU drivers of non-NixOS distros, and this needs none.
  env = lib.optionalAttrs pkgs.stdenv.hostPlatform.isLinux {
    SDL_VIDEO_DRIVER = "x11";
    SDL_RENDER_DRIVER = "software";
    SDL_FRAMEBUFFER_ACCELERATION = "0";
    # Unlimited redraws are slow with software rendering.
    SDL_MAIN_CALLBACK_RATE = "60";
  };

  # https://devenv.sh/scripts/
  scripts.run-game.exec = ''
    set -e
    cd "$DEVENV_ROOT"
    bin="$DEVENV_STATE/bookmakers-apprentice"
    mkdir -p "$DEVENV_STATE"
    $CC src/*.c -o "$bin" $(pkg-config --cflags --libs sdl3 sdl3-ttf)

    # The game opens ../fonts/ relative to the working directory.
    cd src
    exec "$bin" "$@"
  '';
}
