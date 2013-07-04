#ifndef REPRESENTATIONS_MOTOR_PWM_H
#define REPRESENTATIONS_MOTOR_PWM_H

#include "Representation.h"

/**
 * Motor PWM
 */
struct LegPWM
{
    float pwmHip1;
    float pwmHip2;
    float pwmHip3;
    float pwmKnee;
    float pwmAnkleMotor1;
    float pwmAnkleMotor2;
    float pwmToe;
} __attribute__((packed));

struct RepresentationsMotorPWM
{
    struct Representation mBase;

    struct LegPWM leg[4];
    float pwmSpineMotor[6];
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct MotorPWM: public RepresentationsMotorPWM{} __attribute__((packed));
};
#endif

#endif


