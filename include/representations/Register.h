#ifndef _LIB_REPRESENTATIONS_REGISTER_H
#define _LIB_REPRESENTATIONS_REGISTER_H

#include "Representation.h"
#include "inttypes.h"

// enum for the register types
// ATTENTION: Don't change these values, because they are also used
// in the FPGA-code (-> FPGA-SVN/lib/register/trunk/register_types.vhd)
enum RepresentationsRegisterType {
    REPRESENTATIONS_REGISTER_UINT8 = 0,
    REPRESENTATIONS_REGISTER_INT8,
    REPRESENTATIONS_REGISTER_UINT16,
    REPRESENTATIONS_REGISTER_INT16,
    REPRESENTATIONS_REGISTER_SINGLEFLOAT,
    REPRESENTATIONS_REGISTER_UINT32,
    REPRESENTATIONS_REGISTER_INT32,
    REPRESENTATIONS_REGISTER_DOUBLEFLOAT,
    REPRESENTATIONS_REGISTER_UINT64,
    REPRESENTATIONS_REGISTER_INT64,
    REPRESENTATIONS_REGISTER_ERROR = 255
};

/**
 * the registerId has two bytes
 *
 * NOTE: the maxium values, aka "-1" and "-2", are kindof reserved...
 */
typedef uint16_t RepresentationsRegisterId;

/**
 * special reserved values
 */
#define REPRESENTATIONS_REGISTER_DYNAMIC_ID (RepresentationsRegisterId)(-1)
#define REPRESENTATIONS_REGISTER_INVALID_ID (RepresentationsRegisterId)(-2)

/**
 * this "union" is used to transparently transmit different sized types inisde
 * the same binary message
 *
 * NOTE: this is slightly inefficient, as the message has the same size for
 * "uint8_t" and "double" types.
 */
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
namespace representations
{
    typedef RepresentationsRegisterId RegisterId;
    typedef RepresentationsRegisterValue RegisterValue;
    typedef enum RepresentationsRegisterType RegisterType;
}
#endif

/**
 * message sent from the gui to the device under test
 */
struct RegisterValueQuery
{
    struct Representation mBase;
    RepresentationsRegisterId mRegisterId;
} __attribute__((packed));

/**
 * sent from the gui to the device under test
 */
struct RegisterValueWrite
{
    struct Representation mBase;
    RepresentationsRegisterId mRegisterId;
    uint8_t mType;
    RepresentationsRegisterValue mValue;
} __attribute__((packed));

/**
 * response of device under test after receiving a RegisterValueQuery
 */
struct RegisterValueResponse
{
    struct Representation mBase;
    RepresentationsRegisterId mRegisterId;
    uint8_t mType;
    RepresentationsRegisterValue mValue;
} __attribute__((packed));

/**
 * response of device under test after receiving a RegisterDescriptionQuery
 */
struct RegisterDescriptionQuery
{
    struct Representation mBase;
    RepresentationsRegisterId mRegisterId;
} __attribute__((packed));

/**
 * response of device under test after receiving a RegisterDescriptionQuery
 */
struct RegisterDescriptionResponse
{
    struct Representation mBase;
    RepresentationsRegisterId mRegisterId;
    /* a string describing the register follows this struct,
     * similar to the TXT records in DNS (RFC1464). Example:
     *  "name=Frequency,desc=Foo bar stuff.,min=1,max=16000000,default=12000000"
     *  "name=Bla,desc=Other value."  */
} __attribute__((packed));

/**
 * sent from the gui to the device to set, clear or toggle bits, specified in their
 * corresponding mask
 */
struct RegisterValueMaskedWrite
{
    struct Representation mBase;
    RepresentationsRegisterId mRegisterId;
    uint8_t mType;
    RepresentationsRegisterValue mBitClear; //specified bits will be cleared
    RepresentationsRegisterValue mBitSet; //specified bits will be set
    RepresentationsRegisterValue mBitToggle; //specified bits will be toggled
} __attribute__((packed));


#ifdef __cplusplus
namespace representations
{
    struct RegisterValueQuery : public ::RegisterValueQuery {} __attribute__((packed));
    struct RegisterValueWrite : public ::RegisterValueWrite {} __attribute__((packed));
    struct RegisterValueResponse : public ::RegisterValueResponse {} __attribute__((packed));
    struct RegisterDescriptionQuery : public ::RegisterDescriptionQuery {} __attribute__((packed));
    struct RegisterDescriptionResponse : public ::RegisterDescriptionResponse {} __attribute__((packed));
    struct RegisterValueMaskedWrite : public ::RegisterValueMaskedWrite {} __attribute__((packed));
} //of namespace
#endif

#endif //of guard
