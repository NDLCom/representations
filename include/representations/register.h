#ifndef _LIB_REPRESENTATIONS_REGISTER_H
#define _LIB_REPRESENTATIONS_REGISTER_H

#include "representation.h"
#include "inttypes.h"

#define REPRESENTATIONS_REGISTER_UINT8         0
#define REPRESENTATIONS_REGISTER_INT8          1
#define REPRESENTATIONS_REGISTER_UINT16        2
#define REPRESENTATIONS_REGISTER_INT16         3
#define REPRESENTATIONS_REGISTER_SINGLEFLOAT   4
#define REPRESENTATIONS_REGISTER_UINT32        5
#define REPRESENTATIONS_REGISTER_INT32         6
#define REPRESENTATIONS_REGISTER_DOUBLEFLOAT   7
#define REPRESENTATIONS_REGISTER_UINT64        8
#define REPRESENTATIONS_REGISTER_INT64         9
#define REPRESENTATIONS_REGISTER_ERROR       255

typedef uint16_t RepresentationsRegisterId;

typedef union
{
    uint8_t uint8;
    int8_t int8;
    uint16_t uint16;
    int16_t int16;
    uint32_t uint32;
    int32_t int32;
    float singleFloat;
    double doubleFloat;
    uint64_t uint64;
    int64_t int64;
} RepresentationsRegisterValue;

#ifdef __cplusplus
namespace Representations
{
    typedef RepresentationsRegisterId RegisterId;
    typedef RepresentationsRegisterValue RegisterValue;
}
#endif

/* sent from the gui to the device under test */
struct RegisterValueQuery
{
    struct Representation mBase;
    RepresentationsRegisterId mRegisterId;
} __attribute__((packed));

/* sent from the gui to the device under test */
struct RegisterValueWrite
{
    struct Representation mBase;
    RepresentationsRegisterId mRegisterId;
    uint8_t mType;
    RepresentationsRegisterValue mValue;
} __attribute__((packed));

/* response of device under test after receiving a RegisterValueQuery */
struct RegisterValueResponse
{
    struct Representation mBase;
    RepresentationsRegisterId mRegisterId;
    uint8_t mType;
    RepresentationsRegisterValue mValue;
} __attribute__((packed));

/* response of device under test after receiving a RegisterDescriptionQuery */
struct RegisterDescriptionQuery
{
    struct Representation mBase;
    RepresentationsRegisterId mRegisterId;
} __attribute__((packed));

/* response of device under test after receiving a RegisterDescriptionQuery */
struct RegisterDescriptionResponse
{
    struct Representation mBase;
    RepresentationsRegisterId mRegisterId;
    /* a string describing the register follows this struct,
     * similar to the TXT records in DNS (RFC1464). Example:
     *  "name=Frequency,desc=Foo bar stuff.,min=1,max=16000000,default=12000000"
     *  "name=Bla,desc=Other value."  */
} __attribute__((packed));


#ifdef __cplusplus
namespace Representations
{
    struct RegisterValueQuery : public ::RegisterValueQuery {} __attribute__((packed));
    struct RegisterValueWrite : public ::RegisterValueWrite {} __attribute__((packed));
    struct RegisterValueResponse : public ::RegisterValueResponse {} __attribute__((packed));
    struct RegisterDescriptionQuery : public ::RegisterDescriptionQuery {} __attribute__((packed));
    struct RegisterDescriptionResponse : public ::RegisterDescriptionResponse {} __attribute__((packed));
}; //of namespace
#endif

#endif //of guard
