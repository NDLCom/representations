# representations

When electronic devices are communicating with each other, they need a common
data representation to serialize and deserialize data. This libraray defines a
set of messages as [c-structs](include/representations) in a number of header
files. Each distinct message is identified by the id contained in the first byte of a
received binary blob, which is choosen before compile-time in [names.c](src/names.c).

## adding new types

- add your new type header like so 

  ```cpp
  #ifndef REPRESENTATIONS_MYTYPE_H
  #define REPRESENTATIONS_MYTYPE_H
  
  #include "include/Representation.h"
  
  struct MyType {
      /** inheritance the c-way: */
      struct Representation mBase;
      /** your actual payload */
      float value;
  } __attribute__((packed));
  
  #ifdef __cplusplus
  namespace representations {
      struct Acceleration : public ::Acceleration {} __attribute__((packed));
  }
  #endif
  
  #endif
  ```
- modify [names.c](src/names.c) to create a database for later stages:

  ```diff
  diff --git a/src/names.c b/src/names.c
  index 931568b..d9c0d59 100644
  --- a/src/names.c
  +++ b/src/names.c
  @@ -145,6 +145,8 @@ static const struct RepresentationsNamesEntry representationsDatabase[] =
       
       {202, "ForwardDynamicsMessage", FIXED_PACKET_SIZE, "ForwardDynamicsMessage.h"},
       {203, "BackwardDynamicsMessage", FIXED_PACKET_SIZE, "BackwardDynamicsMessage.h"},
  +
  +    {230, "MyType", FIXED_PACKET_SIZE, "MyType.h"},
       
       // end-of-list
       {0,0,0,0}
  ```

## History

![DFKI](doc/dfki-logo.png)

Developed at [DKFI RIC Bremen](http://robotik.dfki-bremen.de/en/startpage.html)
during the iStruct and SeeGrip projects
