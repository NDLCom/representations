/**
 * @file include/representations/Recupera_Hand_Telemetry.h
 *
 * @author Roman Szczuka
 * @date Oktober 2016
 */
#ifndef RECUPERA_HAND_TELEMETRY_H
#define RECUPERA_HAND_TELEMETRY_H

#include "Representation.h"

struct Recupera_Hand_Telemetry {
    struct Representation mBase;

    uint8_t joystick:5;
    uint8_t button:1;
    uint8_t notaus:1;
    uint8_t free:1;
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
