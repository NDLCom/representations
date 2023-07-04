/**
 * @file include/representations/RecuperaHandTelemetry.h
 *
 * @author Roman Szczuka
 * @date Oktober 2016
 */
#ifndef REPRESENTATIONS_TRANSFITHANDTELEMETRY_H
#define REPRESENTATIONS_TRANSFITHANDTELEMETRY_H

#include "Representation.h"

struct TransFitHandTelemetry {
    struct Representation mBase;
    uint8_t button;
    uint8_t notaus;
    uint16_t force[3];
    //uint16_t poti[3];
    uint8_t servo[3];

} __attribute__((packed));

#ifdef __cplusplus
namespace representations {
struct TransFitHandTelemetry
    : public ::TransFitHandTelemetry {
} __attribute__((packed));
}
#endif /*__cplusplus*/

#endif /*REPRESENTATIONS_TRANSFITHANDTELEMETRY_H*/
