/**
 * @file include/representations/walking_state.h
 */

#ifndef REPRESENTATIONS_WALKING_STATE
#define REPRESENTATIONS_WALKING_STATE

#include "representations/representation.h"

struct RepresentationsWalkingState
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a RepresentationsPing-pointer to struct Representation pointer
     * and access the members (pPing->mBase.mId will be accessible as pRepr->mId).
     */
    struct Representation mBase;

    /**
     * Current phase for each leg.
     * \sa enum Kinematics::Walking::Phase.
     */
    uint8_t mActivePhase[4];

    /**
     * Progress inside the active phase.
     * 0 at start to 65535 at (expected) end.
     */
    uint16_t mActivePhaseProgress;

    /*
     * add more data here.
     * cycle time, speed, ...
     */
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    typedef ::RepresentationsWalkingState WalkingState;
};

         
#endif

#endif
