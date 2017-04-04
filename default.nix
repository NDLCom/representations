{ stdenv
, cmake, pkgconfig
, lib_ndlcom
, package
}:

stdenv.mkDerivation rec {
  name = package.name;
  src = package.src;

  nativeBuildInputs = [ pkgconfig lib_ndlcom cmake ];
  enableParallelBuilding = true;
  hardeningDisable = [ "all" ];
}
