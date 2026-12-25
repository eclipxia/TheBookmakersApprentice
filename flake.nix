{
  description = "The Bookmaker's Apprentice";

  inputs.nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";

  outputs =
    { self, nixpkgs }:
    let
      inherit (nixpkgs) lib;
      forAllSystems =
        f:
        lib.genAttrs [ "x86_64-linux" "aarch64-linux" "aarch64-darwin" ] (
          system: f nixpkgs.legacyPackages.${system}
        );
    in
    {
      packages = forAllSystems (pkgs: {
        default = pkgs.stdenv.mkDerivation {
          pname = "bookmakers-apprentice";
          version = self.shortRev or self.dirtyShortRev or "dev";

          src = lib.fileset.toSource {
            root = ./.;
            fileset = lib.fileset.unions [
              ./src
              ./fonts
            ];
          };

          nativeBuildInputs = [
            pkgs.pkg-config
            pkgs.makeWrapper
          ];
          buildInputs = [
            pkgs.sdl3
            pkgs.sdl3-ttf
          ];

          buildPhase = ''
            runHook preBuild
            $CC src/*.c -o bookmakers-apprentice $(pkg-config --cflags --libs sdl3 sdl3-ttf)
            runHook postBuild
          '';

          # The game opens ../fonts/ relative to the working directory, so
          # start it from a src/ directory that sits next to fonts/.
          installPhase = ''
            runHook preInstall
            share=$out/share/bookmakers-apprentice
            mkdir -p $share/src
            cp -r fonts $share/
            install -Dm755 bookmakers-apprentice $out/libexec/bookmakers-apprentice
            makeWrapper $out/libexec/bookmakers-apprentice $out/bin/bookmakers-apprentice \
              --chdir $share/src ${
                # Render on the CPU through X11/XWayland. Nix-built programs
                # cannot load the GPU drivers of non-NixOS distros.
                lib.optionalString pkgs.stdenv.hostPlatform.isLinux (
                  lib.concatStringsSep " " [
                    "--set SDL_VIDEO_DRIVER x11"
                    "--set SDL_RENDER_DRIVER software"
                    "--set SDL_FRAMEBUFFER_ACCELERATION 0"
                    # Unlimited redraws are slow with software rendering.
                    "--set SDL_MAIN_CALLBACK_RATE 60"
                  ]
                )
              }
            runHook postInstall
          '';

          meta.mainProgram = "bookmakers-apprentice";
        };
      });

      formatter = forAllSystems (pkgs: pkgs.nixfmt-tree);
    };
}
