#ifndef REPRESENTATIONS_MOTOR_CURRENT_H
#define REPRESENTATIONS_MOTOR_CURRENT_H

#include "Representation.h"

struct LegCurrent
{
    /**
     * Motor Current (TODO: in mA (?))
     */
    float currentHip0;
    float currentHip1;
    float currentHip2;
    float currentKnee;
    float currentAnkleMotorLeft;
    float currentAnkleMotorRight;
    float currentToe;
};

struct RepresentationsMotorCurrent
{
    struct Representation mBase;
    struct LegCurrent leg[4];
    float spineCurrent [7];
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct MotorCurrent: public RepresentationsMotorCurrent {} __attribute__((packed));
}; //of namespace
#endif

#endif
