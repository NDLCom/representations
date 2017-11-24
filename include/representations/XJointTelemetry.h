#ifndef _XJOINTTELEMETRY_H_
#define _XJOINTTELEMETRY_H_

#include "Representation.h"

/**
 * 68 byte telemetry values
 */
struct XJointTelemetry
{
    uint16_t state;

    int16_t position;
    int16_t speed;
    int16_t current;
    int16_t pwm;
    int16_t temperature;

    uint16_t error_flags;
    uint32_t protector_flags;

    int16_t adc128s102_values[8];
    int16_t mcp3208_values[8];
    int16_t ad7888_values[8];

    uint16_t error_flags2;

    uint16_t adc_valid[3];

    uint16_t debug;
} __attribute__((packed));

/**
 * The message which is send by the X Joints
 * including the XJointTelemetry
 */
struct XJointTelemetryMessage
{
    struct Representation mBase;

    struct XJointTelemetry telemetry;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct XJointTelemetryMessage : public ::XJointTelemetryMessage {} __attribute__((packed));
} //of namespace
#endif

#endif //_XJOINTTELEMETRY_H_
