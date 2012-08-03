#ifndef REPRESENTATIONS_ROBOT_STATUS_H
#define REPRESENTATIONS_ROBOT_STATUS_H

#include "representation.h"

struct RepresentationRobotStatusJoint
{
  uint8_t mFlags;
} __attribute__((packed));

struct RepresentationRobotStatus
{
    struct Representation mBase;

    //the number of legs is hard-coded to avoid a dependency of lib/kinematics.
    RepresentationRobotStatusJoint mLegJoints[4][6];
    RepresentationRobotStatusJoint mSpine;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    typedef RepresentationsRobotStatus RobotStatus;
}; //of namespace
#endif

#endif
