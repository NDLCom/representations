#ifndef REPRESENTATIONS_SCOPE_H
#define REPRESENTATIONS_SCOPE_H

#include "representation.h"
#include "stdint.h"

/**
 * \brief This telegram contains all informations of a measurement at the mdaq2 board.
 */
struct Scope_channelData
{
    struct Representation mBase;

    uint8_t pos_input; /**< which input has been connected to the positive terminal of the instr. amplifier*/
    uint8_t neg_input; /**< which input has been connected to the negative terminal of the instr. amplifier*/
    uint8_t output;    /**< which output has been selected during the measurement*/
    float   voltage;   /**< which voltage has been measured (in V)*/
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    class Scope_channelData: public ::Scope_channelData {} __attribute__((packed));
};
#endif


#endif //of guard
