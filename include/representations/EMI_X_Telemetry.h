/**
 * @file include/representations/ModulelektronikTelemetry.h
 *
 * @author Roman Szczuka
 * @date Juni 2016
 */
#ifndef EMI_X_TELEMETRY_H
#define EMI_X_TELEMETRY_H

#include "Representation.h"

struct EMI_X_Telemetry {
    struct Representation mBase;


    uint8_t interface_id;

    uint8_t interface_ctrl;
    uint8_t interface_status;
    uint8_t interface_error;
    int8_t interface_type;
    int16_t connected_neighbor_id;
    int16_t interface_orientation;
    int8_t percent_motor_position;
    int8_t percent_high_power_led;
    int8_t latch_motor_state;
    int16_t interface_maxVolt;
    int16_t interface_minVolt;
    int16_t interface_actualVolt;
    int16_t interface_maxCurrent;
    int16_t interface_minCurrent;
    int16_t interface_actualCurrent;
    int16_t emergency_open_ms;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations {
struct EMI_X_Telemetry
    : public ::EMI_X_Telemetry {
} __attribute__((packed));
}
#endif /*__cplusplus*/

#endif /*MODULELEKTRONIKTELEMETRY_H*/
