/**
 * @file include/representations/walking.h
 *
 * @author Armin
 * @date August 2011
 */
#ifndef REPRESENTATIONS_WALKING_H
#define REPRESENTATIONS_WALKING_H

#include "representation.h"

/**
 * Command to set the desired walking speed in reference to the body coordinate system.
 * This means that you have to change your walking direction if the posture of the robot changes.
 */
struct RepresentationsWalkingSpeed
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    /**
     * Translational speed. Unit: mm/s.
     */
    int16_t speedX, speedY, speedZ;

    /**
     * Rotational speed. Unit: 1024*rad/s.
     */
    int16_t rotX, rotY, rotZ;
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    class Walking : public ::RepresentationsWalking {} __attribute__((packed));
};
#endif/*__cplusplus*/

#endif/*REPRESENTATIONS_WALKING_H*/

