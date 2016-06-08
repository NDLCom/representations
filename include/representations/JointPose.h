#ifndef _REPRESENTATIONS_JOINT_POSE_H_
#define _REPRESENTATIONS_JOINT_POSE_H_

#include "Representation.h"

/** The target pose of the joints requested by monsterpp. */
struct JointPoseRequested
{
    struct Representation mBase;

    struct {
        float hip1;
        float hip2;
        float hip3;
        float knee;
        float anklePitch;
        float ankleRoll;
        float toe;
    } legs[4];

    struct {
        float translation[3];
        float pitch;
        float roll;
        float yaw;
    } spine;

} __attribute__((packed));

/** The measured pose of the joints. */
struct JointPoseMeasured
{
    struct Representation mBase;

    struct {
        float hip1;        // opt encoder
        float hip2;        // opt encoder
        float hip3;        // opt encoder
        float knee;        // opt encoder
        float anklePitch;  // ic-haus
        float ankleRoll;   // ic-haus
        float ankleYaw;    // ic-haus
        float footRear;    // ic-haus
        float footFront;   // ic-haus
        float toeLeft;     // ic-haus
        float toeRight;    // ic-haus
    } legs[4];

    struct {
        float translation[3];
        float pitch;
        float roll;
        float yaw;
    } spine;

    struct {
        float translation[3];
        float pitch;
        float roll;
        float yaw;
    } head;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    /* within the representations-namepace.
     * To make forward-declarations possible, don't use typedef here. */
    struct JointPoseRequested : public ::JointPoseRequested {} __attribute__((packed));
    struct JointPoseMeasured  : public ::JointPoseMeasured {} __attribute__((packed));
} //of namespace
#endif

#endif
