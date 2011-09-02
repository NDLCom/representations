#ifndef _BLDCJOINTTELEMETRY_H_
#define _BLDCJOINTTELEMETRY_H_

#include "representation.h"

struct BLDCJointTelemetry
{
    uint8_t state;
    uint8_t config;

    uint16_t absolutePosition;
    int16_t position;
    int32_t speed;

    uint8_t PWM;
    uint8_t direction;

    uint16_t current;
    uint16_t phaseCurrent[3];

    int16_t desiredPosition;
    int32_t desiredSpeed;

    uint8_t unused;
    uint8_t ctrlPWM;

    uint16_t unused2;
    uint16_t unused3;

    /* uint16_t state;              // 0 */
    /* uint16_t position;           // 1 */
    /* uint16_t free1;              // 2 */
    /* uint16_t absolute_position;  // 3 */
    /* uint16_t speed;              // 4 */
    /* uint16_t free2;              // 5 */
    /* uint16_t pwm_dir;            // 6 */
    /* uint16_t current;            // 7 */
    /* uint16_t currentA;           // 8 */
    /* uint16_t currentB;           // 9 */
    /* uint16_t currentC;           // 10 */
    /* uint16_t free3;              // 11 */
    /* uint16_t ctrlPWM;            // 12 */
    /* uint16_t desired_position;   // 13 */
    /* uint16_t desired_speed;      // 14 */
    /* uint16_t free4;              // 15 */
} __attribute__((packed));

struct BLDCJointTelemetryMessage
{
    /**
     * Sruct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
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
