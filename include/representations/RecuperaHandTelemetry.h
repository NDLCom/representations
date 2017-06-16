/**
 * @file include/representations/RecuperaHandTelemetry.h
 *
 * @author Roman Szczuka
 * @date Oktober 2016
 */
#ifndef RECUPERAHANDTELEMETRY_H
#define RECUPERAHANDTELEMETRY_H

#include "Representation.h"

struct Recupera_Hand_Telemetry {
    struct Representation mBase;

    uint8_t joystick;
    uint8_t button;
    uint8_t notaus;
    uint8_t free;
    uint16_t force;
    uint8_t servo;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations {
struct Recupera_Hand_Telemetry
    : public ::Recupera_Hand_Telemetry {
} __attribute__((packed));
}
#endif /*__cplusplus*/

#endif /*RECUPERA_HAND_TELEMETRY_H*/
