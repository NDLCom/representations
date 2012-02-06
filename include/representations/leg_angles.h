#ifndef REPRESENTATIONS_LEG_ANGLES_H
#define REPRESENTATIONS_LEG_ANGLES_H

#include "representation.h"

/* defines for the mFlags value */
#define REPRESENTATIONS_LEG_ANGLES_INVALID   (1 << 0)
#define REPRESENTATIONS_LEG_ANGLES_COMMAND   (1 << 1)
#define REPRESENTATIONS_LEG_ANGLES_TELEMETRY (1 << 2)
/** This flag bit indicates that the data structure refers to angular velocities. */
#define REPRESENTATIONS_LEG_ANGLES_SPEED     (1 << 3)
/** This flag bit indicates that the data structure refers to torques. */
#define REPRESENTATIONS_LEG_ANGLES_TORQUE    (1 << 4)

struct RepresentationsLegAngles
{
    struct Representation mBase;

    struct {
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

        uint8_t mFlags; ///< Look at macros above. Set to 0 if there is no data for this leg.
    } mLeg[4]; //the number of legs is hard-coded to avoid a dependency of lib/kinematics.
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct LegAngles : public RepresentationsLegAngles {} __attribute__((packed));
}; //of namespace
#endif

#endif
