#ifndef _BLDCJOINTTELEMETRY_H_
#define _BLDCJOINTTELEMETRY_H_

#include "Representation.h"

/**
 * 16x2 byte telemetry values
 * wich are memory mapped in the suzaku
 */
struct BLDCJointTelemetry
{
    uint8_t state;
    uint8_t error;

    int16_t absolutePosition;
    int16_t position;
    int32_t speed;
    int16_t pwm;

    uint16_t voltage;
    uint16_t current;
    int16_t temperature; // nur maximalwert

    // debug
    int16_t desiredPosition;
    int16_t ctrlPWM;
    int16_t unused[5];
} __attribute__((packed));

struct BLDCJointTelemetryMemoryMap
{
    uint64_t timestamp;

    struct BLDCJointTelemetry telemetry;

} __attribute__((packed));

/**
 * The message which is send by the BLDC Joints
 * including the BLDCJointTelemetry and some
 * debug values
 */
struct BLDCJointTelemetryMessage
{
    struct Representation mBase;

    struct BLDCJointTelemetry telemetry;

    //uint16_t debug[16];

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct BLDCJointTelemetryMessage : public ::BLDCJointTelemetryMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //_BLDCJOINTTELEMETRY_H_
