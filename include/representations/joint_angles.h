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

        /**
         * Rotation around x-Axis. -32767 to 32767: -Pi to Pi
         */
        int16_t rotX;
        int16_t rotY;
        int16_t rotZ;
    } __attribute__((packed));

#ifdef __cplusplus
}; //of namespace
#endif

#endif
