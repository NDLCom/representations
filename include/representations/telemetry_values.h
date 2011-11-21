#ifndef _TELEMETRYVALUES_H_
#define _TELEMETRYVALUES_H_

#include "representation.h"

/**
 * Message with the telemetry values which are
 * send by the motor fpgas (not used anymore by
 * the BLDC Joint (see bldc_joint_telemetry.h)
 */
struct TelemetryValues
{
    struct Representation mBase;

    uint16_t value[16];
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct TelemetryValues : public ::TelemetryValues {} __attribute__((packed));
}; //of namespace
#endif

#endif //_TELEMETRYVALUES_H_
