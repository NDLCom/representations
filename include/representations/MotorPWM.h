#ifndef REPRESENTATIONS_MOTOR_PWM_H
#define REPRESENTATIONS_MOTOR_PWM_H

#include "representation.h"

struct LegPWM
{
    /**
     * Motor PWM
     */
    uint8_t pwmHip0;
    uint8_t pwmHip1;
    uint8_t pwmHip2;
    uint8_t pwmKnee;
    uint8_t pwmAnkleMotorLeft;
    uint8_t pwmAnkleMotorRight;
    uint8_t pwmToe;
};

struct RepresentationsMotorPWM
{
    struct Representation mBase;
    struct LegPWM leg[4];
    uint8_t spinePWM [6];

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct MotorPWM: public RepresentationsMotorPWM{} __attribute__((packed));
}; //of namespace
#endif

#endif


