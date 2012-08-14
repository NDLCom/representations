#ifndef REPRESENTATIONS_LEG_CURRENT_H
#define REPRESENTATIONS_LEG_CURRENT_H

#include "representation.h"

struct RepresentationsLegCurrent
{
    struct Representation mBase;

    struct {
        /**
         * Motor Current (TODO: in mA (?))
         */
        uint16_t mCurrentHip0;
        uint16_t mCurrentHip1;
        uint16_t mCurrentHip2;
        uint16_t mCurrentKnee;
        uint16_t mCurrentAnkleMotorLeft;
        uint16_t mCurrentAnkleMotorRight;
        uint16_t mCurrentToe;

    } __attribute((packed)) mLeg[4]; //the number of legs is hard-coded to avoid a dependency of lib/kinematics.
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct LegCurrent: public RepresentationsLegCurrent {} __attribute__((packed));
}; //of namespace
#endif

#endif
