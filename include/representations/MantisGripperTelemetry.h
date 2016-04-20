#ifndef _MANTISGRIPPERTELEMETRY_H_
#define _MANTISGRIPPERTELEMETRY_H_

#include "Representation.h"

/**
 * 128 byte telemetry values
 */
struct MantisGripperTelemetry
{
    uint16_t state;

    int16_t absolutePosition[8];
    int16_t position[8];
    int32_t speed[8];
    int16_t pwm[8];
    int16_t current[8];

    int16_t temperature; // °C (9.7 fixed float)

    // debug
    int16_t unused[14];
} __attribute__((packed));

/**
 * The message which is send by the BLDC Joints
 * including the MantisGripperTelemetry
 */
struct MantisGripperTelemetryMessage
{
    struct Representation mBase;

    struct MantisGripperTelemetry telemetry;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct MantisGripperTelemetryMessage : public ::MantisGripperTelemetryMessage {} __attribute__((packed));
} //of namespace
#endif

#endif //_MANTISGRIPPERTELEMETRY_H_
