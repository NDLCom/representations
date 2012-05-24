/**
 * @file include/representations/MotionModeCommands.h
 *
 * @author
 * @date  2012
 */
#ifndef REPRESENTATIONS_SEQUENCE_H
#define REPRESENTATIONS_SEQUENCE_H

#include "representation.h"

/**
 *
 */
struct RepresentationsMotionModeCommands
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

//    float jointLeg [7][Kinematics::BigApe::NUMBER_OF_LEGS]; eigentlich werden nur 6 benötigt
    float jointLeg [7][4];

    /**
     * Bit set to enable motors.
     */
    uint32_t mMotorsEnabled;
    uint8_t mMotionMode;
} __attribute__((packed));



struct RepresentationsMotionModeTelemetry
{
    struct Representation mBase;
    uint8_t mMotionMode;
} __attribute__((packed));




#ifdef __cplusplus

namespace Representations
{
	struct MotionModeCommands : public ::RepresentationsMotionModeCommands {} __attribute__((packed));
};

namespace Representations
{
    struct MotionModeTelemetry: public ::RepresentationsMotionModeTelemetry {} __attribute__((packed));
};




#endif/*__cplusplus*/

#endif/*REPRESENTATIONS_WALKING_H*/

