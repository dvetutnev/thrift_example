{
  pkgs ? import <nixpkgs> { },
}:
let
  pkg = pkgs.callPackage ./. { };
in
pkgs.mkShell {
  inputsFrom = [ pkg ];
  packages = with pkgs; [
    qtcreator
    clang-tools
  ];
}
