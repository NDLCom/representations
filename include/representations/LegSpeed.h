#ifndef REPRESENTATIONS_LEG_SPEED_H
#define REPRESENTATIONS_LEG_SPEED_H

#include "representation.h"

struct RepresentationsLegSpeed
{
    struct Representation mBase;

    struct {
        /**
         * Motor Speed (TODO: UNIT???)
         */
        uint16_t mSpeedHip0;
        uint16_t mSpeedHip1;
        uint16_t mSpeedHip2;
        uint16_t mSpeedKnee;
        uint16_t mSpeedAnkleMotorLeft;
        uint16_t mSpeedAnkleMotorRight;
        uint16_t mSpeedToe;

    } __attribute((packed)) mLeg[4]; //the number of legs is hard-coded to avoid a dependency of lib/kinematics.
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct LegSpeed: public RepresentationsLegSpeed{} __attribute__((packed));
}; //of namespace
#endif

#endif
