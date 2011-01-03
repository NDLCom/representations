#ifndef REPRESENTATION_LEG_KINEMATICS_H
#define REPRESENTATION_LEG_KINEMATICS_H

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
    };

#ifdef __cplusplus
}; //of namespace
#endif

#endif
