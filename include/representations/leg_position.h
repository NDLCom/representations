#ifndef REPRESENTATIONS_LEG_POSITION_H
#define REPRESENTATIONS_LEG_POSITION_H

#include "representation.h"


struct RepresentationsLegPosition
{
    /**
     * Sruct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    /**
     * Id of the leg. LeftFront(0), LeftBack(1), RightBack(2), RightFront(3).
     */
    uint8_t mLegId;

    /**
     * Position in X, Y, Z. Unit: mm in Leg-System.
     */    
    int16_t mPos[3];    
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct LegPosition : public ::RepresentationsLegPosition {} __attribute__((packed));
}; //of namespace
#endif

#endif
