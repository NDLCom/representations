#ifndef _SPINEJOINTTELEMETRY_H_
#define _SPINEJOINTTELEMETRY_H_

#include "Representation.h"

/**
 * 20 byte telemetry values
 * for each motor in the spine
 */
struct SpineMotorTelemetry
{
    uint16_t absolutePosition; // TODO: check uint <-> int
    int16_t position;
    int32_t speed;
    int16_t pwm;

    uint16_t current;

    // debug
    int16_t desiredPosition;
    int32_t desiredSpeed;
    int16_t ctrlPWM;
} __attribute__((packed));

/**
 * 128 byte telemetry values 
 * wich are memory mapped in the suzaku
 */
struct SpineJointTelemetry
{
    uint8_t state;
    uint8_t error;

    struct SpineMotorTelemetry motor[6];

    uint16_t jointCurrent;
    int16_t temperature; // nur maximalwert

    uint16_t unused[1];
} __attribute__((packed));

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
