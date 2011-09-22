#ifndef REPRESENTATIONS_TESTLEG_ANGLES_H
#define REPRESENTATIONS_TESTLEG_ANGLES_H

#include "representation.h"

struct RepresentationsTestlegAngles
{
    struct Representation mBase;

    /**
     * Leg number.
     * Front left:  0
     * Back left:   1
     * Back right:  2
     * Front right: 3
     */
    uint8_t mLeg;

    /**
     * Rotations. -32767 to 32767: -Pi to Pi
     */
    int16_t angleHip0;
    int16_t angleHip1;
    int16_t angleHip2;
    int16_t angleKnee;

    uint8_t mInvalid; //0, if this is a valid (reachable) position.
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct TestlegAngles : public RepresentationsTestlegAngles {} __attribute__((packed));
}; //of namespace
#endif

#endif
