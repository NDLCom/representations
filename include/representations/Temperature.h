#ifndef REPRESENTATIONS_TEMPERATURE_H
#define REPRESENTATIONS_TEMPERATURE_H

#include "Representation.h"
#include "stdint.h"

struct Temperature
{
    struct Representation mBase;

    int16_t centiCelsius;

} __attribute__((packed));

struct MaxTemperature
{
    struct Representation mBase;

    uint8_t nodeId;
    float temperature; // °C

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct Temperature : public ::Temperature {} __attribute__((packed));
    struct MaxTemperature : public ::MaxTemperature {} __attribute__((packed));
};
#endif

#endif //of guard
