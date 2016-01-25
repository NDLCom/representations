#ifndef _REPRESENTATIONS_ROBOTSTATUS_H_
#define _REPRESENTATIONS_ROBOTSTATUS_H_

#include "Representation.h"

struct RepresentationsRobotStatusJoint
{
    uint8_t telemetryAvailable;
    uint16_t state;
    /* uint8_t error; */
    /* uint8_t warning; */
} __attribute__((packed));

struct RepresentationsRobotStatus
{
    struct Representation mBase;

    //the number of legs is hard-coded to avoid a dependency of lib/kinematics.
    struct RepresentationsRobotStatusJoint mLegJoints[4][6];
    struct RepresentationsRobotStatusJoint mSpine;
    struct RepresentationsRobotStatusJoint mHead;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    //typedef RobotStatus RepresentationsRobotStatus;
    struct RobotStatus : public ::RepresentationsRobotStatus {} __attribute__((packed));
} //of namespace
#endif

#endif //_REPRESENTATIONS_ROBOTSTATUS_H_
