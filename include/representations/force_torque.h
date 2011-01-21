#ifndef REPRESENTATIONS_FORCE_TORQUE_H
#define REPRESENTATIONS_FORCE_TORQUE_H

#include "representation.h"

#ifdef __cplusplus
namespace Representations
{
#endif
    struct ForceTorque
    {
        /**
         * Sruct inheritance the c way: it is always possible to
         * cast a struct Timestamp pointer to struct Representation pointer
         * and access the members (base.mId).
         */
        struct Representation mBase;
        float forceX;
        float forceY;
        float forceZ;
        float torqueX;
        float torqueY;
        float torqueZ;
    } __attribute__((packed));

#ifdef __cplusplus
}; //of namespace
#endif

#endif
