#ifndef _REPRESENTATIONS_CAPIO_MOTOR_H_
#define _REPRESENTATIONS_CAPIO_MOTOR_H_

#include "Representation.h"

struct RepresentationsCapioMotor
{
    /**
     * Message for the CAPIO A-DEX
     * over all three values.
     */
    struct Representation mBase;
    uint8_t a;
    uint8_t b;
    uint8_t c;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct RepresentationsCapioMotor : public ::RepresentationsCapioMotor {} __attribute__((packed));
};
#endif

#endif/*_REPRESENTATIONS_CAPIO_LINEAR_MOTOR_H_*/
