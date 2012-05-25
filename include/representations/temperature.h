#ifndef REPRESENTATIONS_TEMPERATURE_H
#define REPRESENTATIONS_TEMPERATURE_H

#include "representation.h"
#include "stdint.h"


struct Temperature
{
    struct Representation mBase;

    // 0x01: Thermometer in Demonstration-DMS-Board: TC77-Temp1
    // 0x02: Thermometer in Demonstration-DMS-Board: TC77-Temp2
    uint8_t thermometerId;
    int16_t centiCelsius;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct Temperature : public ::Temperature {} __attribute__((packed));
};
#endif

#endif //of guard
