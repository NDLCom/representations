#ifndef _BLDCJOINTTELEMETRY_H_
#define _BLDCJOINTTELEMETRY_H_

#include "Representation.h"

/**
 * 32 byte telemetry values
 */
struct BLDCJointTelemetry
{
    uint16_t state;
    uint8_t error;
    uint8_t warning;

    int16_t absolutePosition;
    int16_t position;
    int32_t speed;
    int16_t pwm;

    uint16_t voltage;    // mV
    uint16_t current;    // mA
    int16_t temperature; // °C (8.8 fixed float)

    // debug
    int16_t desiredPosition;
    int16_t ctrlPWM;
    int16_t unused[4];
} __attribute__((packed));

/**
 * This struct is for memory mapping
 */
struct BLDCJointTelemetryMemoryMap
{
    uint64_t timestamp;

    struct BLDCJointTelemetry telemetry;

} __attribute__((packed));

/**
 * The message which is send by the BLDC Joints
 * including the BLDCJointTelemetry
 */
struct BLDCJointTelemetryMessage
{
    struct Representation mBase;

    struct BLDCJointTelemetry telemetry;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct BLDCJointTelemetryMessage : public ::BLDCJointTelemetryMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //_BLDCJOINTTELEMETRY_H_
