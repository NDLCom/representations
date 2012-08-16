#ifndef REPRESENTATIONS_LEG_PWM_H
#define REPRESENTATIONS_LEG_PWM_H

#include "representation.h"

struct RepresentationsLegPWM
{
    struct Representation mBase;

    struct {
        /**
         * Motor PWM
         */
        uint8_t mPWMHip0;
        uint8_t mPWMHip1;
        uint8_t mPWMHip2;
        uint8_t mPWMKnee;
        uint8_t mPWMAnkleMotorLeft;
        uint8_t mPWMAnkleMotorRight;
        uint8_t mPWMToe;

    } __attribute((packed)) mLeg[4]; //the number of legs is hard-coded to avoid a dependency of lib/kinematics.
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct LegPWM: public RepresentationsLegPWM{} __attribute__((packed));
}; //of namespace
#endif

#endif
