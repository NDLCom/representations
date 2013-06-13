#ifndef _HEADJOINTTELEMETRY_H_
#define _HEADJOINTTELEMETRY_H_

#include "Representation.h"

/**
 * 32 byte telemety values
 */
struct HeadJointTelemetry
{
    uint8_t state;
    uint8_t error;

    uint16_t servoPosition[6];

    // debug
    uint16_t desiredPosition[6];
    uint16_t unused[3];
};

/**
 * The message which is send by the
 * Head joint (monsterpp)
 */
struct HeadJointTelemetryMessage
{
    struct Representation mBase;

    struct HeadJointTelemetry telemetry;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct HeadJointTelemetryMessage : public ::HeadJointTelemetryMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //_HEADJOINTTELEMETRY_H_
