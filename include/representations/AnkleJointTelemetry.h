#ifndef _ANKLEJOINTTELEMETRY_H_
#define _ANKLEJOINTTELEMETRY_H_

#include "Representation.h"

/**
 * 48 byte telemetry values
 */
struct AnkleJointTelemetry
{
    uint16_t state;
    uint8_t error;
    uint8_t warning;

    int16_t pitch; // y
    int16_t roll;  // x
    int16_t yaw;   // z

    int32_t position[2];
    int32_t speed[2];
    int16_t pwm[2];
    uint16_t motorCurrent[2];

    uint16_t voltage;    // mV
    uint16_t current;    // mA
    int16_t temperature; // °C (8.8 fixed float)

    // debug
    int32_t desiredPosition[2];
} __attribute__((packed));

/**
 * This struct is for memory mapping
 */
struct AnkleJointTelemetryMemoryMap
{
    uint64_t timestamp;

    struct AnkleJointTelemetry telemetry;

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
}; //of namespace
#endif

#endif //_ANKLEJOINTTELEMETRY_H_
