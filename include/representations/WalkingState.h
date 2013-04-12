/**
 * @file include/representations/WalkingState.h
 */

#ifndef REPRESENTATIONS_WALKING_STATE
#define REPRESENTATIONS_WALKING_STATE

#include "Representation.h"

struct RepresentationsWalkingState
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a RepresentationsPing-pointer to struct Representation pointer
     * and access the members (pPing->mBase.mId will be accessible as pRepr->mId).
     */
    struct Representation mBase;

    /** Progress in walking cycle from 0 (front-left touchdown)
     *  to 65535.
     */
    uint16_t cycleProgress;

    /**
     * Current phase for each leg.
     * \sa enum kinematics::Walking::Phase.
     */
    uint8_t activePhase[4];

    /**
     * Progress inside the active phase.
     * 0 at start to 65535 at (expected) end.
     */
    uint16_t activePhaseProgress[4];

    /*
     * add more data here.
     * cycle time, speed, ...
     */
} __attribute__((packed));

struct RepresentationsCurrentPhase
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a RepresentationsPing-pointer to struct Representation pointer
     * and access the members (pPing->mBase.mId will be accessible as pRepr->mId).
     */
    struct Representation mBase;

    /**
     * Current phase detected by sensor processing devices
     * \sa enum kinematics::Walking::Phase.
     */
    uint8_t mCurrentPhase;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    //if we use typedef here, there can not be a forward-declaration
    //like "namespace representations { struct WalkingState; }".
    struct WalkingState: ::RepresentationsWalkingState {};
    struct CurrentPhase: ::RepresentationsCurrentPhase {};
};


#endif

#endif
