#ifndef REPRESENTATIONS_LEG_SPEED_H
#define REPRESENTATIONS_LEG_SPEED_H

#include "Representation.h"

struct RepresentationsLegSpeed
{
    struct Representation mBase;

    struct {
        /**
         * Motor Speed (TODO: UNIT???)
         */
        float mSpeedHip0;
        float mSpeedHip1;
        float mSpeedHip2;
        float mSpeedKnee;
        float mSpeedAnkleMotorLeft;
        float mSpeedAnkleMotorRight;
        float mSpeedToe;

    } __attribute((packed)) mLeg[4]; //the number of legs is hard-coded to avoid a dependency of lib/kinematics.
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct LegSpeed: public RepresentationsLegSpeed{} __attribute__((packed));
}; //of namespace
#endif

#endif
