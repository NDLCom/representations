#ifndef REPRESENTATIONS_LEG_TEMPERATURE_H
#define REPRESENTATIONS_LEG_TEMPERATURE_H

#include "representation.h"

struct RepresentationsLegTemperature
{
    struct Representation mBase;

    struct {
        /**
         * Temperature (TODO in °C (?))
         * 12.4 fix point
         */
        float mTempHip0;
        float mTempHip1;
        float mTempHip2;
        float mTempKnee;
        float mTempAnkleJoint;
    } __attribute((packed)) mLeg[4]; //the number of legs is hard-coded to avoid a dependency of lib/kinematics.
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct LegTemperature : public RepresentationsLegTemperature {} __attribute__((packed));
}; //of namespace
#endif

#endif
