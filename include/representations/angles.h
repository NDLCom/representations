#ifndef REPRESENTATIONS_ANGLES_H
#define REPRESENTATIONS_ANGLES_H

#include "representation.h"

#define MAX_NO_ANGLES 6

struct Angles
{
    /**
     * Sruct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;
    /**
     * Number of valid angles
     */
    uint8_t mNumberOfAngles;
    /**
     * Angles: -32767 to 32767: -Pi to Pi
     */
    int16_t mAngle[MAX_NO_ANGLES];
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct JointAngles : public ::JointAngles {} __attribute__((packed));
}; //of namespace
#endif

#endif
