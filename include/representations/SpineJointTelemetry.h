#ifndef _SPINEJOINTTELEMETRY_H_
#define _SPINEJOINTTELEMETRY_H_

#include "Representation.h"

/**
 * 20 byte telemetry values
 * for each motor in the spine
 */
struct SpineMotorTelemetry
{
    int16_t absolutePosition;
    int16_t position;
    int32_t speed;
    int16_t pwm;

    uint16_t current; // mA

    // debug
    int16_t desiredPosition;
    int16_t ctrlPWM;
    int16_t unused[2];
} __attribute__((packed));

/**
 * 136 byte telemetry values of the
 * whole spine with all motors
 */
struct SpineJointTelemetry
{
    uint16_t state;
    uint8_t error;
    uint8_t warning;

    struct SpineMotorTelemetry motor[6];

    uint16_t voltage;    // mV
    uint16_t current;    // mA
    int16_t temperature; // °C (8.8 fixed float)

    // debug
    int16_t unused[3];
} __attribute__((packed));

/**
 * This struct is for memory mapping
 */
struct SpineJointTelemetryMemoryMap
{
    uint64_t timestamp;

    struct SpineJointTelemetry telemetry;

} __attribute__((packed));

/**
 * The message which is send by the Spine 
 * including the SpineJointTelemetry
 */
struct SpineJointTelemetryMessage
{
    struct Representation mBase;

    struct SpineJointTelemetry telemetry;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct SpineMotorTelemetry : public ::SpineMotorTelemetry {} __attribute__((packed));
    struct SpineJointTelemetry : public ::SpineJointTelemetry {} __attribute__((packed));
    struct SpineJointTelemetryMessage : public ::SpineJointTelemetryMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //_SPINEJOINTTELEMETRY_H_
