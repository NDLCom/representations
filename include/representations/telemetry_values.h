#ifndef _TELEMETRYVALUES_H_
#define _TELEMETRYVALUES_H_

#include "representation.h"

struct TelemetryValues
{
    /**
     * Sruct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    uint16_t value[32];
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct TelemetryValues : public ::TelemetryValues {} __attribute__((packed));
}; //of namespace
#endif

#endif //_TELEMETRYVALUES_H_
