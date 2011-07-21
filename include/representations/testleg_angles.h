#ifndef REPRESENTATIONS_TESTLEG_ANGLES_H
#define REPRESENTATIONS_TESTLEG_ANGLES_H

#include "representation.h"

struct RepresentationsTestlegAngles
{
    struct Representation mBase;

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
