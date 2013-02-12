/**
 * @file include/representations/SequenceCommnd.h
 *
 * @author
 * @date  2012
 */
#ifndef REPRESENTATIONS_SEQUENCECOMMAND_H
#define REPRESENTATIONS_SEQUENCECOMMAND_H

#include "representation.h"

enum { STOP=0, WALKING, SEQUENCE, POSTURE }; // TODO: das muesste hier weg und in eine 'globalere' Datei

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

    float mTimeToReachPosition; //in seconds
    float jointLeg [7][4]; // the number of legs is hard-coded to avoid a dependency of lib/kinematics. unit: radian

    float spineX;
    float spineY;
    float spineZ;
    /** Rotation in yaw-pitch-roll order (executed after translation from shoulder to hip part) */
    float spineYaw;
    float spinePitch;
    float spineRoll;

} __attribute__((packed));


#ifdef __cplusplus

namespace representations
{
    struct SequenceCommand : public ::RepresentationsSequenceCommand {} __attribute__((packed));
};

#endif/*__cplusplus*/

#endif/*REPRESENTATIONS_SEQUENCECOMMAND_H*/

