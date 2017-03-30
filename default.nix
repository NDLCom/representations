{ stdenv
, cmake, pkgconfig
, actualSrc ? ./.
, ndlcom
, ... }:

stdenv.mkDerivation rec {

  name = "representations";

  src = actualSrc;

  nativeBuildInputs = [ pkgconfig ndlcom cmake ];
  enableParallelBuilding = true;
  hardeningDisable = [ "all" ];
}
