#ifndef REPRESENTATIONS_MOTOR_SPEED_H
#define REPRESENTATIONS_MOTOR_SPEED_H

#include "Representation.h"

/**
 * Motor Speed (TODO: UNIT???)
 */
struct LegSpeed
{
    float speedHip1;
    float speedHip2;
    float speedHip3;
    float speedKnee;
    float speedAnkleMotor1;
    float speedAnkleMotor2;
    float speedToe;
} __attribute__((packed));

struct RepresentationsMotorSpeed
{
    struct Representation mBase;

    struct LegSpeed leg[4];
    float speedSpineMotor[6];
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct MotorSpeed: public RepresentationsMotorSpeed {} __attribute__((packed));
};
#endif

#endif
