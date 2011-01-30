#ifndef REPRESENTATIONS_TEMPERATURE_H
#define REPRESENTATIONS_TEMPERATURE_H

#include "representation.h"
#include "stdint.h"

#ifdef __cplusplus
namespace Representations
{
#endif

    struct Temperature
    {
        struct Representation mBase;

        // 0x01: Thermometer in Demonstration-DMS-Board: TC77-Temp1
        // 0x02: Thermometer in Demonstration-DMS-Board: TC77-Temp2
        uint8_t thermometerId;
        int16_t centiCelsius;

    } __attribute__((packed));

#ifdef __cplusplus
}; //of namespace
#endif

#endif //of guard
