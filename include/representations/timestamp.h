#ifndef REPRESENTATIONS_TIMESTAMP_H
#define REPRESENTATIONS_TIMESTAMP_H

#include "representation.h"

#ifdef __cplusplus
namespace Representations
{
#endif
    struct Timestamp
    {
        /**
         * Sruct inheritance the c way: it is always possible to
         * cast a struct Timestamp pointer to struct Representation pointer
         * and access the members (base.mId).
         */
        struct Representation mBase;

        float mMillis;
    } __attribute__((packed));

#ifdef __cplusplus
}; //of namespace
#endif

#endif
