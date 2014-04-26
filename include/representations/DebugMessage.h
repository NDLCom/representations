#ifndef REPRESENTATIONS_DEBUG_MESSAGE_H
#define REPRESENTATIONS_DEBUG_MESSAGE_H

#include "Representation.h"

#define REPRESENTATIONS_DEBUG_MESSAGE_DEBUG 0
#define REPRESENTATIONS_DEBUG_MESSAGE_INFO 1
#define REPRESENTATIONS_DEBUG_MESSAGE_WARNING 2
#define REPRESENTATIONS_DEBUG_MESSAGE_ERROR 3
#define REPRESENTATIONS_DEBUG_MESSAGE_CRITICAL 4
struct DebugMessage
{
    /**
     * Struct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    /** Use values from the defindes above or the c++ enum below */
    uint8_t mLevel;

    /* append string after this struct (this allows a dynamic size) */
} __attribute__((packed));


#ifdef __cplusplus
namespace representations
{
    struct DebugMessage: public ::DebugMessage
    {
        enum Level
        {
            DEBUG = REPRESENTATIONS_DEBUG_MESSAGE_DEBUG,
            INFO = REPRESENTATIONS_DEBUG_MESSAGE_INFO,
            WARNING = REPRESENTATIONS_DEBUG_MESSAGE_WARNING,
            ERROR = REPRESENTATIONS_DEBUG_MESSAGE_ERROR,
            CRITICAL = REPRESENTATIONS_DEBUG_MESSAGE_CRITICAL
        };
    } __attribute__((packed));
}; //of namespace
#endif

#endif
