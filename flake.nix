{
  description = "MoTE, *the* modal text editor.";

  inputs = {
    nixpkgs.url = "github:nixos/nixpkgs/nixos-unstable";
  };

  outputs =
    { self, nixpkgs }:
    let
      systems = [ "x86_64-linux" ];
      syspkgs = system: nixpkgs.legacyPackages.${system};
      devShell =
        system:
        let
          pkgs = syspkgs system;
        in
        pkgs.mkShell {
          name = "mote-env";
          nativeBuildInputs = with pkgs; [
            bear
            graphviz
            mandoc
            redo-c
            uncrustify
          ];
        };
      nest =
        keys: thing:
        if builtins.length keys == 0 then
          thing
        else
          { ${builtins.head keys} = nest (builtins.tail keys) thing; };
    in
    builtins.foldl' (
      {
        devShells ? { },
      }:
      system: {
        devShells = devShells // (nest [ system "default" ] (devShell system));
      }
    ) { } systems;
}
