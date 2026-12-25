{ pkgs, ... }:

{
  # https://devenv.sh/languages/
  languages.c.enable = true;

  # https://devenv.sh/packages/
  packages = [
    pkgs.pkg-config
    pkgs.sdl3
    pkgs.sdl3-ttf
  ];
}
