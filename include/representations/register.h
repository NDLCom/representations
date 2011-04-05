#ifndef _LIB_REPRESENTATIONS_REGISTER_H
#define _LIB_REPRESENTATIONS_REGISTER_H

#include "representation.h"
#include "stdint.h"

#define REPRESENTATIONS_REGISTER_UINT8         0
#define REPRESENTATIONS_REGISTER_INT8          1
#define REPRESENTATIONS_REGISTER_UINT16        2
#define REPRESENTATIONS_REGISTER_INT16         3
#define REPRESENTATIONS_REGISTER_SINGLEFLOAT   4
#define REPRESENTATIONS_REGISTER_UINT32        5
#define REPRESENTATIONS_REGISTER_INT32         6
#define REPRESENTATIONS_REGISTER_DOUBLEFLOAT   7
#define REPRESENTATIONS_REGISTER_ERROR       255

typedef uint16_t representationsRegisterId_t;

typedef union
{
    uint8_t uint8;
    int8_t int8;
    uint16_t uint16;
    int16_t int16;
    uint32_t uint32;
    int32_t int32_t;
    float singleFloat;
    double doubleFloat;
} representationsValue_t;

/* used in ValueSet.mFlags to request an acknowledgement. */
#define REPRESENTATIONS_REGISTER_FLAG_ACK                    1
/* used in ValueRequest.mFlags to also request a RegisterDescription
#define REPRESENTATIONS_REGISTER_FLAG_DESCRIPTION            2
/* used in ValueResponse if the response was generated
 * using the delay in ValueRequest. */
#define REPRESENTATIONS_REGISTER_FLAG_REPEAT                 4

/* sent from the gui to the device under test */
struct RepresentationsRegisterQuery
{
    struct Representation mBase;
    representationsRegisterId_t mRegisterId;
    uint8_t mFlags;
    /* if not 0, transmit value again after _ milliseconds. */
    uint16_t valueLoopDelay;
} __attribute__((packed));

/* sent from the gui to the device under test */
struct RepresentationsRegisterValueSet
{
    struct Representation mBase;
    representationsRegisterId_t mRegisterId;
    uint8_t mFlags;
    uint8_t mType;
    representationsRegisterValue_t mValue;

} __attribute__((packed));

/* response of device under test after receiving a RegisterValueQuery */
struct RepresentationsRegisterValueResponse
{
    struct Representation mBase;
    representationsRegisterId_t mRegisterId;
    uint16_r mResponseToPacketCounter; //packet counter of ValueRequest/ValueSet
    uint8_t mType;
    representationsRegisterValue_t mValue;
} __attribute__((packed));

/* response of device under test after receiving a RegisterValueQuery */
struct RepresentationsRegisterDescription
{
    struct Representation mBase;
    representationsRegisterId_t mRegisterId;
    /* a string describing the register follows this struct,
     * similar to the TXT records in DNS (RFC1464). Example:
     *  "name=Frequency,desc=Foo bar stuff.,min=1,max=16000000,default=12000000"
     *  "name=Bla,desc=Other value."  */
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    typedef struct RepresentationsRegisterValueQuery RegisterValueQuery;
    typedef struct RepresentationsRegisterValueQuery RegisterValueSet;
    typedef struct RepresentationsRegisterValueResponse RegisterValueResponse;
    typedef struct RepresentationsRegisterDescription RegisterDescription;
}; //of namespace
#endif

#endif //of guard
