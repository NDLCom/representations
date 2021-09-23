/**
 * @file include/representations/EMUS_BMS.h
 *
 * @author Roman Szczuka
 * @date September 2021
 */
#ifndef EMUS_BMS_H
#define EMUS_BMS_H

#include "Representation.h"

struct RepresentationsLipoTelemetry {
    struct Representation mBase;
    uint8_t batterry_number;
    uint8_t charging_state;
    float voltage;
    float current;
    float SOC;
    uint32_t pin_status_flags;
    uint16_t max_battary_temp;
    uint16_t max_ballancer_temp;	
    /*cell voltages in mV */
    int16_t cells_voltage_mv[16];

} __attribute__((packed));

#ifdef __cplusplus
namespace representations {
struct EMUS_BMS
    : public ::RepresentationsEMUS_BMS {
} __attribute__((packed));
}
#endif /*__cplusplus*/

#endif /*EMUS_BMS_H*/
