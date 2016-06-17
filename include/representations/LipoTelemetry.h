/**
 * @file include/representations/LipoTelemetry.h
 *
 * @author Roman Szczuka
 * @date Oktober 2015
 */
#ifndef LIPOTELEMETRY_H
#define LIPOTELEMETRY_H

#include "Representation.h"

struct RepresentationsLipoTelemetry {
    struct Representation mBase;

    /*cell voltages in mV */
    int16_t cells_voltage_mv[12];
    
    int32_t state_of_charge_mAh; // SOC
    int32_t current_mA;
    int32_t deci_temp;
    uint8_t accu_cell_count;
    uint8_t lipo_error;
    uint32_t operating_seconds_meter;
    uint8_t charging_state;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations {
struct LipoTelemetry
    : public ::RepresentationsLipoTelemetry {
} __attribute__((packed));
}
#endif /*__cplusplus*/

#endif /*LIPOTELEMETRY_H*/
