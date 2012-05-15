#ifndef _SPINETELEMETRY_H_
#define _SPINETELEMETRY_H_

#include "representation.h"

/**
 * 20 byte telemetry values
 * for each motor in the spine
 */
struct SpineMotorTelemetry
{
    uint16_t absolutePosition;
    int16_t position;
    int32_t speed;

    uint8_t pwm;
    uint8_t direction;

    uint16_t motorCurrent;

    int16_t desiredPosition;
    int32_t desiredSpeed;

    uint8_t ctrlPWM;
    uint8_t unused;
} __attribute__((packed));

/**
 * 128 byte telemetry values 
 * wich are memory mapped in the suzaku
 */
struct SpineJointTelemetry
{
    uint8_t config;
    uint8_t state;

    struct SpineMotorTelemetry motor[6];

    uint16_t jointCurrent;

    uint16_t unused[2];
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
namespace Representations
{
    struct SpineMotorTelemetry : public ::SpineMotorTelemetry {} __attribute__((packed));
    struct SpineJointTelemetry : public ::SpineJointTelemetry {} __attribute__((packed));
    struct SpineJointTelemetryMessage : public ::SpineJointTelemetryMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //_SPINETELEMETRY_H_
