#ifndef REPRESENTATIONS_ANGULAR_OFFSET_REQUEST_H
#define REPRESENTATIONS_ANGULAR_OFFSET_REQUEST_H

#include "representation.h"

#ifdef __cplusplus
namespace Representations
{
#endif
    struct AngularOffsetRequest
    {
        /**
         * Sruct inheritance the c way: it is always possible to
         * cast a struct Timestamp pointer to struct Representation pointer
         * and access the members (base.mId).
         */
        struct Representation mBase;

        /**
         * Rotation around axis. -32767 to 32767: -Pi to Pi
         */
        int16_t angleX;
        int16_t angleY;
        int16_t angleZ;
    } __attribute__((packed));

#ifdef __cplusplus
}; //of namespace
#endif

#endif
