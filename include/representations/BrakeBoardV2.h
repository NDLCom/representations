#ifndef BRAKEBOARDV2_TELEMETRY_H_
#define BRAKEBOARDV2_TELEMETRY_H_

#include "Representation.h"


//this Board is used by Registers only

struct BrakeBoardV2Telemetry
{
    struct Representation mBase;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct BrakeBoardV2Telemetry : public ::BrakeBoardV2Telemetry {} __attribute__((packed));
} //of namespace
#endif

#endif //BRAKEBOARDV2_TELEMETRY_H_
