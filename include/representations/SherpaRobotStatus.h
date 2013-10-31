#ifndef _REPRESENTATIONS_SHERPAROBOTSTATUS_H_
#define _REPRESENTATIONS_SHERPAROBOTSTATUS_H_

#include "Representation.h"

struct RepresentationsSherpaRobotStatusJoint
{
    uint16_t state;
    uint8_t error;
    uint8_t warning;
} __attribute__((packed));

struct RepresentationsSherpaRobotStatus
{
    struct Representation mBase;

    //the number of legs is hard-coded to avoid a dependency of lib/kinematics.
    struct RepresentationsSherpaRobotStatusJoint mLegJoints[4][6];
    struct RepresentationsSherpaRobotStatusJoint mManipulator[6];
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    //typedef SherpaRobotStatus RepresentationsSherpaRobotStatus;
    struct SherpaRobotStatus : public ::RepresentationsSherpaRobotStatus {} __attribute__((packed));
}; //of namespace
#endif

#endif //_REPRESENTATIONS_SHERPAROBOTSTATUS_H_
