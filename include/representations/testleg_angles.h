#ifndef REPRESENTATIONS_TESTLEG_ANGLES_H
#define REPRESENTATIONS_TESTLEG_ANGLES_H

#include "representation.h"

struct BLDCJointTelemetry
{
    uint16_t state;              // 0
    uint16_t position;           // 1
    uint16_t free1;              // 2
    uint16_t absolute_position;  // 3
    uint16_t speed;              // 4
    uint16_t free2;              // 5
    uint16_t pwm_dir;            // 6
    uint16_t current;            // 7
    uint16_t currentA;           // 8
    uint16_t currentB;           // 9
    uint16_t currentC;           // 10
    uint16_t free3;              // 11
    uint16_t ctrlPWM;            // 12
    uint16_t desired_position;   // 13
    uint16_t desired_speed;      // 14
    uint16_t free4;              // 15
} __attribute__((packed));

struct AnkleTelemetry
{
    uint16_t state;                   // 0
    uint16_t position_motor1;         // 1
    uint16_t encoder_pos_low_motor1;  // 2
    uint16_t encoder_pos_high_motor1; // 3
    uint16_t speed_motor1;            // 4
    uint16_t pwm_dir_motor1;          // 5
    uint16_t current_motor1;          // 6
    uint16_t free1;                   // 7
    uint16_t position_motor2;         // 8
    uint16_t encoder_pos_low_motor2;  // 9
    uint16_t encoder_pos_high_motor2; // 10
    uint16_t desired_lut_position;    // 11
    uint16_t pwm_dir_motor2;          // 12
    uint16_t current_motor2;          // 13
    uint16_t free2;                   // 14
    uint16_t free3;                   // 15
} __attribute__((packed));

struct ToeTelemetry
{
    uint16_t values[8];
} __attribute__((packed));

struct SpineTelemetry
{
    uint16_t values[32];
} __attribute__((packed));

enum {ENABLE=1, DISABLE_LIMITER=16};

struct BLDCJointCommands
{
    uint8_t config;
    //uint8_t position_low;
    //uint8_t position_high;
    int16_t position; // (-45degree: -2950, 0degree: 0, 45degree: 2950)
    //uint8_t max_speed_low;
    //uint8_t max_speed_mid;
    //uint8_t max_speed_high;
    //uint8_t free1;
    uint32_t max_speed; // only 24 bits are used (slow test speed: <2000, high test speed: ca. 20000)
    uint8_t free2;
} __attribute__((packed));

struct AnkleCommands
{
    uint8_t values[16];
} __attribute__((packed));

struct ToeCommands
{
    uint8_t values[8];
} __attribute__((packed));

struct SpineCommands
{
    uint8_t values[32];
} __attribute__((packed));

struct LegTelemetry
{
    struct BLDCJointTelemetry bldc_joint[4];
    struct AnkleTelemetry ankle_joint;
    struct ToeTelemetry toe;
} __attribute__((packed));

struct LegCommands
{
    struct BLDCJointCommands bldc_joint[4];
    struct AnkleCommands ankle_joint;
    struct ToeCommands toe;
} __attribute__((packed));

struct RobotFPGAMemoryMap
{
    const struct LegTelemetry leg_telemetry[4];
    const struct SpineTelemetry spine_telemetry;
    struct LegCommands leg_commands[4];
    struct SpineCommands spine_commands;
} __attribute__((packed));

struct RepresentationsTestlegAngles
{
    struct Representation mBase;

    /**
     * Leg number.
     * Front left:  0
     * Back left:   1
     * Back right:  2
     * Front right: 3
     */
    uint8_t mLeg;

    /**
     * Rotations. -32767 to 32767: -Pi to Pi
     */
    int16_t angleHip0;
    int16_t angleHip1;
    int16_t angleHip2;
    int16_t angleKnee;

    uint8_t mInvalid; //0, if this is a valid (reachable) position.
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct TestlegAngles : public RepresentationsTestlegAngles {} __attribute__((packed));
}; //of namespace
#endif

#endif
