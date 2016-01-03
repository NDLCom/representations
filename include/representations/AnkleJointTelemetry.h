#ifndef _ANKLEJOINTTELEMETRY_H_
#define _ANKLEJOINTTELEMETRY_H_

#include "Representation.h"

/**
 * 48 byte telemetry values
 */
struct AnkleJointTelemetry
{
    uint16_t state;

    // absolute positions (ic-haus)
    int16_t pitch;
    int16_t roll;
    int16_t yaw;

    int16_t position[2];
    int32_t speed[2];
    int16_t pwm[2];
    int16_t motorCurrent[2]; // mA

    uint16_t voltage;    // mV
    uint16_t current;    // mA
    int16_t temperature; // °C (9.7 fixed float)

    // debug
    int16_t desiredPosition[2];
    int16_t unused[5];
} __attribute__((packed));

/**
 * The message which is send by the Ankle Joints
 * including the AnkleJointTelemetry
 */
struct AnkleJointTelemetryMessage
{
    struct Representation mBase;

    struct AnkleJointTelemetry telemetry;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct AnkleJointTelemetryMessage : public ::AnkleJointTelemetryMessage {} __attribute__((packed));
} //of namespace
#endif

#endif //_ANKLEJOINTTELEMETRY_H_
