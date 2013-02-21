#ifndef _ANKLEJOINTTELEMETRY_H_
#define _ANKLEJOINTTELEMETRY_H_

#include "representation.h"

/**
 * 48 byte telemetry values
 * wich are memory mapped in the suzaku
 */
struct AnkleJointTelemetry
{
    uint8_t state;
    uint8_t error;

    int16_t pitch; // y
    int16_t roll;  // x
    int16_t yaw;   // z

    int32_t position[2];
    int32_t speed[2];
    int16_t pwm[2];
    uint16_t motorCurrent[2];

    uint16_t voltage;
    uint16_t current;
    int16_t temperature; // nur maximalwert

    // debug
    int16_t desiredPitch;
    int16_t desiredRoll;
    int16_t unused[3];
} __attribute__((packed));

struct AnkleJointTelemetryMemoryMap
{
    uint64_t timestamp;

    struct AnkleJointTelemetry telemetry;

} __attribute__((packed));

/**
 * The message which is send by the Ankle Joints
 * including the AnkleJointTelemetry and some
 * debug values
 */
struct AnkleJointTelemetryMessage
{
    struct Representation mBase;

    struct AnkleJointTelemetry telemetry;

    //uint16_t debug[16];

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct AnkleJointTelemetryMessage : public ::AnkleJointTelemetryMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //_ANKLEJOINTTELEMETRY_H_
