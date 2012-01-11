#ifndef _BLDCJOINTTELEMETRY_H_
#define _BLDCJOINTTELEMETRY_H_

#include "representation.h"

/**
 * 32 byte telemetry values 
 * wich are memory mapped in the suzaku
 */
struct BLDCJointTelemetry
{
    uint8_t config;
    uint8_t state;

    uint16_t absolutePosition;
    int16_t position;
    int32_t speed;

    uint8_t pwm;
    uint8_t direction;

    uint16_t motorCurrent;
    uint16_t jointCurrent;
    uint16_t phaseCurrent[3];

    int16_t positionCtrlInput;
    int32_t speedCtrlInput;

    uint8_t ctrlPWM;
    uint8_t unused;

    uint16_t unused2;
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

    uint16_t debug[16];
    
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct BLDCJointTelemetryMessage : public ::BLDCJointTelemetryMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //_BLDCJOINTTELEMETRY_H_
