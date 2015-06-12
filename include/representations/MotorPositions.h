#ifndef _REPRESENTATIONS_MOTOR_POSITIONS_H_
#define _REPRESENTATIONS_MOTOR_POSITIONS_H_

#include "Representation.h"

struct MotorPositionsDesired
{
    struct Representation mBase;

    struct {
        int16_t hip1;
        int16_t hip2;
        int16_t hip3;
        int16_t knee;
        int32_t ankleMotor1;
        int32_t ankleMotor2;
        int16_t toeMotor;
    } legs[4] __attribute__((packed));

    float spineMotor[6];

} __attribute__((packed));

struct MotorPositionsMeasured
{
    struct Representation mBase;

    struct {
        int16_t hip1;
        int16_t hip2;
        int16_t hip3;
        int16_t knee;
        int32_t ankleMotor1;
        int32_t ankleMotor2;
        int16_t toeMotor;
    } legs[4] __attribute__((packed));

    int16_t spineMotor[6];

} __attribute__((packed));


#ifdef __cplusplus
namespace representations
{
    /* within the representations-namepace.
     * To make forward-declarations possible, don't use typedef here. */
    struct MotorPositionsDesired  : public ::MotorPositionsDesired {} __attribute__((packed));
    struct MotorPositionsMeasured : public ::MotorPositionsMeasured {} __attribute__((packed));
} //of namespace
#endif

#endif
