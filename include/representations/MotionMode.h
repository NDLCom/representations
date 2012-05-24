/**
 * @file include/representations/MotionModeCommands.h
 *
 * @author
 * @date  2012
 */
#ifndef REPRESENTATIONS_MOTIONMODE_H
#define REPRESENTATIONS_MOTIONMODE_H

#include "representation.h"

enum { STOP=0, WALKING, SEQUENCE };

/**
 *
 */
struct RepresentationsSequenceCommand
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    float jointLeg [7][4]; // the number of legs is hard-coded to avoid a dependency of lib/kinematics.

} __attribute__((packed));

struct RepresentationsMotionMode
{
    struct Representation mBase;

    /**
     * Bit set to enable motors.
     */
    uint32_t mMotorsEnabled;

    /**
     * Bit set to set the motion mode
     */
    uint8_t mMotionMode;
} __attribute__((packed));


#ifdef __cplusplus

namespace Representations
{
    struct SequenceCommand : public ::RepresentationsSequenceCommand {} __attribute__((packed));
    struct MotionMode: public ::RepresentationsMotionMode {} __attribute__((packed));
};

#endif/*__cplusplus*/

#endif/*REPRESENTATIONS_MOTIONMODE_H*/

