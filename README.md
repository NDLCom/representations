# representations

This repository holds the payload definition for most (?) packages in the
NDLCom universe.

Design ideas:

- each packet is a packed C struct in a [headerfile](include/representations)
  (and POD c++ alias thingys)
- every packet holds a `mBase` struct at the beginning with a packetId `mId` and a
  `timestamp` in microseconds

This is used to generate three files:

- a vhdl-mapping for packet id to symbol, put into the folder "vhdl", located
  inside this repository
- a header for mapping packet id to symbol, put inside the build-tree. Use
  pkg-config to retrieve the needed compiler-flags
- a common yaml-file containing _all_ information from [names.c](src/names.c)

Limit usage of advanced C language feature. Unions and bitfields are a pain in
the ass.

## adding new packet types

First: think if you really need a new packet type ;-) The global namespace is
limited to 255 different packages, for ever... If you cannot use registers:

- declare your new struct in a header [here](include/representations)
- manually insert relevant information into [names.c](src/names.c)

# represupport

Some packet types have common behaviour associated, so a set of helper functions
can be provided to handle these. This is rather advanced, so no official
documentation given ;-)

## usage with NDLComBridge

Two examples provided. See [repreClient.c](tools/repreClient.c) and
[repreClient.cpp](tools/repreClient.cpp).

# TODO

- clean generated targets in CMakeLists
- add better generated tests, like compare c to c++ size, and test for POD'ness
