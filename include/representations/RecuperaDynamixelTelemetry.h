/**
 * @file include/representations/RecuperaDynamixelTelemetry.h
 *
 * @author Marc Tabie
 * @date 29.09.2020
 */
#ifndef RECUPERA_DYNAMIXEL_TELEMETRY_H
#define RECUPERA_DYNAMIXEL_TELEMETRY_H

#include "Representation.h"

struct RecuperaDynamixelTelemetry {
    int8_t errors;
    int16_t present_current;
    int32_t present_velocity;
    int32_t present_position;
} __attribute__((packed));

struct RecuperaDynamixelTelemetryMessage {

    struct Representation mBase;

    struct RecuperaDynamixelTelemetry telemetry;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations {
    struct RecuperaDynamixelTelemetryMessage
        : public ::RecuperaDynamixelTelemetryMessage {
    } __attribute__((packed));
}
#endif /*__cplusplus*/

#endif /*RECUPERA_DYNAMIXEL_TELEMETRY_H*/
