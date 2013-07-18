#ifndef ROBOTPOSE_H
#define ROBOTPOSE_H

#include "Representation.h"

struct MyRobotPose {
    float x;
    float y;
    float z;
    float yaw;
    float pitch;
    float roll;
} __attribute__((packed));

struct RobotPoseRequest
{
    struct Representation mBase;
    struct MyRobotPose legs[4];
    struct MyRobotPose bodyFront2rest; // actually is shoulder2body but renaming would break plot scripts
    struct MyRobotPose bodyRear2rest; // actually is hip2body but renaming would break plot scripts
} __attribute__((packed));

struct RobotPoseMeasured
{
    struct Representation mBase;
    struct MyRobotPose legs[4];
    struct MyRobotPose bodyFront2rest;
    struct MyRobotPose bodyRear2rest;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    /* within the representations-namepace.
     * To make forward-declarations possible, don't use typedef here. */
    struct RobotPoseMeasured: public ::RobotPoseRequest {} __attribute__((packed));
    struct RobotPoseRequest: public ::RobotPoseRequest {} __attribute__((packed));
}; //of namespace
#endif

#endif /*ROBOTPOSE_H*/
