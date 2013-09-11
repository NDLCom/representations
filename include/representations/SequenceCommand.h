/**
 * @file include/representations/SequenceCommnd.h
 *
 * @author
 * @date  2012
 */
#ifndef REPRESENTATIONS_SEQUENCECOMMAND_H
#define REPRESENTATIONS_SEQUENCECOMMAND_H

#include "Representation.h"

/**
 * This names a current "MotionMode" for the robot. Actually the content of a register in monsterpp.
 * can be queried/changed by the gui _and_ inside monsterpp.
 */
enum MonsterMotionMode
{
    STOP = 0,
    WALKING,
    JOINT_SPACE_SEQUENCE
};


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

    float spineTranslationX;
    float spineTranslationY;
    float spineTranslationZ;
    /** Rotation in yaw-pitch-roll order (executed after translation from shoulder to hip part) */
    float spineRotationYaw;
    float spineRotationPitch;
    float spineRotationRoll;

    float headTranslationX;
    float headTranslationY;
    float headTranslationZ;
    float headRotationYaw;
    float headRotationPitch;
    float headRotationRoll;

} __attribute__((packed));


#ifdef __cplusplus

namespace representations
{
    struct SequenceCommand : public ::RepresentationsSequenceCommand {} __attribute__((packed));
};

#endif/*__cplusplus*/

#endif/*REPRESENTATIONS_SEQUENCECOMMAND_H*/

