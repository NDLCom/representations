#ifndef REPRESENTATIONS_ACCELEROMETER_H
#define REPRESENTATIONS_ACCELEROMETER_H

#include "representation.h"

#ifdef __cplusplus
namespace Representations
{
#endif
    struct Accelerometer
    {
        /**
         * Sruct inheritance the c way: it is always possible to
         * cast a struct Timestamp pointer to struct Representation pointer
         * and access the members (base.mId).
         */
        struct Representation mBase;
        int16_t accelX;
        int16_t accelY;
        int16_t accelZ;
    } __attribute__((packed));

#ifdef __cplusplus
}; //of namespace
#endif

#endif
