#ifndef _REPRESENTATIONS_ACCELERATION_H_
#define _REPRESENTATIONS_ACCELERATION_H_

#include "representation.h"

struct Acceleration
{
    /**
     * One measurement of current acceleration in m/s^2, obtained from LIS3LV02DQ,
     * over all three axis.
     */
    struct Representation mBase;
    double accX;
    double accY;
    double accZ;
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct Acceleration : public ::Acceleration {} __attribute__((packed));
};
#endif

#endif/*_REPRESENTATIONS_ACCELERATION_H_*/
