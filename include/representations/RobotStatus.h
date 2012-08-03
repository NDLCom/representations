#ifndef REPRESENTATIONS_ROBOT_STATUS_H
#define REPRESENTATIONS_ROBOT_STATUS_H

#include "representation.h"

struct RepresentationsRobotStatusJoint
{
    uint8_t mState;
    uint8_t mError;
} __attribute__((packed));

struct RepresentationsRobotStatus
{
    struct Representation mBase;

    //the number of legs is hard-coded to avoid a dependency of lib/kinematics.
    struct RepresentationsRobotStatusJoint mLegJoints[4][6];
    struct RepresentationsRobotStatusJoint mSpine;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    //typedef RobotStatus RepresentationsRobotStatus;
    struct RobotStatus : public ::RepresentationsRobotStatus {} __attribute__((packed));
}; //of namespace
#endif

#endif
