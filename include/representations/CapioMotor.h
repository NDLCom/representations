#ifndef _REPRESENTATIONS_CAPIO_MOTOR_H_
#define _REPRESENTATIONS_CAPIO_MOTOR_H_

#include "Representation.h"

struct RepresentationsCapioMotor
{
    struct Representation mBase;
    /**
     * Message for the CAPIO A-DEX
     * over all three values.
     */
    //struct Representation mBase;
    uint8_t flags;
    uint8_t icHaus_MU1[3];
    uint8_t icHaus_MH_1_2[3];
    uint8_t icHaus_MU2[3];
    uint8_t icHaus_MU3[3];
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct RepresentationsCapioMotor : public ::RepresentationsCapioMotor {} __attribute__((packed));
};
#endif

#endif/*_REPRESENTATIONS_CAPIO_MOTOR_H_*/
