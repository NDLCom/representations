# representations

This repository holds the payload defintion for most (?) packages in the
NDLCom universe.

Design ideas:

- each packet is a packed C struct in a [headerfile](include/representations)
  (and POD c++ alias thingys)
- every packet holds a "mBase" struct at the beginning with a "packet id" and a
  "timestamp"

This is used to generate three files:

- a vhdl-mapping for packet id to symbol
- a header for mapping packet id to symbol
- a common yaml-file containing _all_ information from [names.c](src/names.c)

Limit usage of advanced C language feature. Unions and bitfields are a pain in
the ass.

## adding new packet types

First: think if you really need a new packet type ;-) The global namespace is
limited to 255 different packages, for ever... If you cannot use registers:

- declare your new struct in a header
- manually insert relevant information into [src/names.c](src/names.c)
- run the "test" target (which does not much in the moment...)

# represupport

Some packet types have common behaviour accociated, so a set of helper functions
can be provided to handle these. This is rather advanced, so no official
documentation given ;-)

# TODO

- clean generated targets in CMakeLists
- add better generated tests, like compare c to c++ size, and test for POD'ness
