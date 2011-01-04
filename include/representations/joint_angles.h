#ifndef REPRESENTATIONS_JOINT_ANGLES_H
#define REPRESENTATIONS_JOINT_ANGLES_H

#include "representation.h"

#ifdef __cplusplus
namespace Representations
{
#endif
    struct JointAngles
    {
        /**
         * Sruct inheritance the c way: it is always possible to
         * cast a struct Timestamp pointer to struct Representation pointer
         * and access the members (base.mId).
         */
        struct Representation mBase;
        uint16_t angleA;
        uint16_t angleB;
        uint16_t angleC;
        uint16_t angleD;
    } __attribute__((packed));

#ifdef __cplusplus
}; //of namespace
#endif

#endif
