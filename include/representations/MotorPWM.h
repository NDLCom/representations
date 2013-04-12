#ifndef REPRESENTATIONS_MOTOR_PWM_H
#define REPRESENTATIONS_MOTOR_PWM_H

#include "Representation.h"

struct LegPWM
{
    /**
     * Motor PWM
     */
    int16_t pwmHip0;
    int16_t pwmHip1;
    int16_t pwmHip2;
    int16_t pwmKnee;
    uint8_t pwmAnkleMotorLeft;
    uint8_t pwmAnkleMotorRight;
    int16_t pwmToe;
};

struct RepresentationsMotorPWM
{
    struct Representation mBase;
    struct LegPWM leg[4];
    int16_t spinePWM [6];

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct MotorPWM: public RepresentationsMotorPWM{} __attribute__((packed));
}; //of namespace
#endif

#endif


