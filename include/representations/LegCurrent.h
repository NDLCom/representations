#ifndef REPRESENTATIONS_LEG_CURRENT_H
#define REPRESENTATIONS_LEG_CURRENT_H

#include "Representation.h"

struct RepresentationsLegCurrent
{
    struct Representation mBase;

    struct {
        /**
         * Motor Current (TODO: in mA (?))
         */
        float mCurrentHip0;
        float mCurrentHip1;
        float mCurrentHip2;
        float mCurrentKnee;
        float mCurrentAnkleMotorLeft;
        float mCurrentAnkleMotorRight;
        float mCurrentToe;

    } __attribute((packed)) mLeg[4]; //the number of legs is hard-coded to avoid a dependency of lib/kinematics.
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct LegCurrent: public RepresentationsLegCurrent {} __attribute__((packed));
}; //of namespace
#endif

#endif
