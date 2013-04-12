#ifndef _REPRESENTATIONS_ACCELERATION_H_
#define _REPRESENTATIONS_ACCELERATION_H_

#include "Representation.h"

struct Acceleration
{
    /**
     * One measurement of current acceleration in m/s^2, obtained from LIS3LV02DQ,
     * over all three axis.
     */
    struct Representation mBase;
    float accX;
    float accY;
    float accZ;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct Acceleration : public ::Acceleration {} __attribute__((packed));
};
#endif

#endif/*_REPRESENTATIONS_ACCELERATION_H_*/
