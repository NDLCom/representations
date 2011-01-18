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
        int16_t forceX;
        int16_t forceY;
        int16_t forceZ;
        int16_t torqueX;
        int16_t torqueY;
        int16_t torqueZ;
    } __attribute__((packed));

#ifdef __cplusplus
}; //of namespace
#endif

#endif
