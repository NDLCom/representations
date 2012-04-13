#ifndef _ANKLEJOINTTELEMETRY_H_
#define _ANKLEJOINTTELEMETRY_H_

#include "representation.h"

/**
 * 32 byte telemetry values 
 * wich are memory mapped in the suzaku
 */
struct AnkleJointTelemetry
{
    uint8_t config;
    uint8_t state;

    uint16_t pitch;
    uint16_t roll;
    uint16_t yaw;

    int32_t position[2];
    int32_t speed[2];

    uint8_t pwm[2];
    uint8_t direction[2];

    uint16_t motorCurrent[2];

    uint16_t unused;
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
namespace Representations
{
    struct AnkleJointTelemetryMessage : public ::AnkleJointTelemetryMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //_ANKLEJOINTTELEMETRY_H_
