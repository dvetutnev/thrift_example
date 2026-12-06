{
  stdenv,
  thrift,
  cmake,
  ninja,
  lib,
}:
stdenv.mkDerivation {
  name = "thrift_example";
  buildInputs = [
    thrift
  ];
  nativeBuildInputs = [
    thrift
    cmake
    ninja
  ];
  src = lib.cleanSource ./.;
}
