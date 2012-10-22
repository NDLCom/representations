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
/** This flag indicates that the measured data is from the absolute encoders (ICHAUS). Still in radian! */
#define REPRESENTATIONS_LEG_ANGLES_ICHAUS    (1 << 5)

struct RepresentationsLegAngles
{
    struct Representation mBase;

    /** Progress in walking cycle from 0 (front-left touchdown)
     *  to 1. */
    float mWalkingCycleProgress;

    struct {
        /**
         * Rotations (position or speed in rad or rad/second).
         * order of the joints is the same as in the kinematic chain.
         */
        float mAngleHip0;
        float mAngleHip1;
        float mAngleHip2;
        float mAngleKnee;

        float mAngleAnkleY; ///< pitch of ankle joint
        float mAngleAnkleX; ///< roll
        float mAngleAnkleZ; ///< yaw

        float mAngleHeel;     ///< angle between x-y-plane and heel
        float mAngleFore;     ///< angle between x-y-plane and fore foot
        float mAngleLeftToe;  ///< angle between fore foot and left toe
        float mAngleRightToe; ///< angle between fore foot and rigth toe

        uint8_t mFlags; ///< Look at macros above. Set to 0 if there is no data for this leg.
    } __attribute((packed)) mLeg[4]; //the number of legs is hard-coded to avoid a dependency of lib/kinematics.
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct LegAngles : public RepresentationsLegAngles {} __attribute__((packed));
}; //of namespace
#endif

#endif
