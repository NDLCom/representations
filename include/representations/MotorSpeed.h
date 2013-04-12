#ifndef REPRESENTATIONS_MOTOR_SPEED_H
#define REPRESENTATIONS_MOTOR_SPEED_H

#include "Representation.h"

struct LegSpeed
{
    /**
     * Motor Speed (TODO: UNIT???)
     */
    float speedHip0;
    float speedHip1;
    float speedHip2;
    float speedKnee;
    float speedAnkleMotorLeft;
    float speedAnkleMotorRight;
    float speedToe;
};

struct RepresentationsMotorSpeed
{
    struct Representation mBase;
    struct LegSpeed leg[4];
    float spineSpeed[6];
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct MotorSpeed: public RepresentationsMotorSpeed {} __attribute__((packed));
}; //of namespace
#endif

#endif
