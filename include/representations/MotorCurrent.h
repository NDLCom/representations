#ifndef REPRESENTATIONS_MOTOR_CURRENT_H
#define REPRESENTATIONS_MOTOR_CURRENT_H

#include "Representation.h"

/**
 * Motor Currents (in mA)
 */
struct LegCurrent
{
    float currentHip1;
    float currentHip2;
    float currentHip3;
    float currentKnee;
    float currentAnkle;
    float currentAnkleMotor1;
    float currentAnkleMotor2;
    float currentToe;
} __attribute__((packed));

struct RepresentationsMotorCurrent
{
    struct Representation mBase;

    struct LegCurrent leg[4];

    float currentSpine;
    float currentSpineMotor[6];

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct MotorCurrent: public RepresentationsMotorCurrent {} __attribute__((packed));
};
#endif

#endif
