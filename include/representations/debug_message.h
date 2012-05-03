#ifndef REPRESENTATIONS_DEBUG_MESSAGE_H
#define REPRESENTATIONS_DEBUG_MESSAGE_H

#include "representation.h"


    struct DebugMessage
    {
        /**
         * Sruct inheritance the c way: it is always possible to
         * cast a struct Timestamp pointer to struct Representation pointer
         * and access the members (base.mId).
         */
        struct Representation mBase;

        /* append string after this struct (this allows a dynamic size) */
    } __attribute__((packed));


#ifdef __cplusplus
namespace Representations
{
    struct DebugMessage: public ::DebugMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif
