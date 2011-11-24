#ifndef REPRESENTATIONS_TESTLEG_ANGLES_H
#define REPRESENTATIONS_TESTLEG_ANGLES_H

#include "representation.h"

/* defines for the mFlags value */
#define REPRESENTATIONS_TESTLEG_ANGLES_INVALID   (1 << 0)
#define REPRESENTATIONS_TESTLEG_ANGLES_COMMAND   (1 << 1)
#define REPRESENTATIONS_TESTLEG_ANGLES_TELEMETRY (1 << 2)
/** This flag bit indicates that the data structure refers to angular velocities. */
#define REPRESENTATIONS_TESTLEG_ANGLES_SPEED     (1 << 3)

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
     * We use larger (int32 instead of int16) variables to send higher speeds than 1 turn per second.
     */
    int32_t mAngleHip0;
    int32_t mAngleHip1;
    int32_t mAngleHip2;
    int32_t mAngleKnee;

    int32_t mAngleAnkleX; ///< roll of ankle joint
    int32_t mAngleAnkleY; ///< pitch
    int32_t mAngleAnkleZ; ///< yaw

    uint8_t mFlags; ///< Look at macros above.
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct TestlegAngles : public RepresentationsTestlegAngles {} __attribute__((packed));
}; //of namespace
#endif

#endif
