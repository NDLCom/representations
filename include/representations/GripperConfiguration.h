/**
 * @file include/representations/GripperConfiguration.h
 *
 * @author Peter Kampmann
 * @date November 2013
 */
#ifndef REPRESENTATIONS_GRIPPERCONFIGURATION_H_
#define REPRESENTATIONS_GRIPPERCONFIGURATION_H_

#include "Representation.h"

#define graspPoseFree 0
#define tweezerGraspPose 1
#define starGraspPose 2 
#define allFingersParallel 3

struct RepresentationsGripperConfiguration
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    /** Toggle between 1 and 0, to set and reset sensor offsets */
    uint8_t resetOffsets;

    float contactThreshold;

    /** enables behavior that moves the gripper as long as the contactThreshold value
     * has not been reached.
     */
    uint8_t enableMoveTillContact;

    /** enables behavior that tracks the force center of each tactile sensor element */
    uint8_t detectForceCenter;

    /** threshold when sensel values should be taken into account for force center calculation */
    float forceCenterThreshold;

    /** several grasp configurations of the gripper */
    uint8_t graspConfig;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct RepresentationsGripperConfiguration : public ::RepresentationsGripperConfiguration {} __attribute__((packed));
};
#endif/*__cplusplus*/

#endif/*REPRESENTATIONS_GRIPPER_STATE_H*/

