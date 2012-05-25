#ifndef REPRESENTATIONS_DISTANCE_SI1120_H
#define REPRESENTATIONS_DISTANCE_SI1120_H

#include "representation.h"


struct DistanceSI1120
{
    struct Representation mBase;
    uint16_t distance_mm;
    uint16_t colorRatio;
    uint8_t mode;
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct DistanceSI1120 : public ::DistanceSI1120 {} __attribute__((packed));

}; //of namespace
#endif

#endif//_REPRESENTATIONS_DISTANCE_SI1120_H

