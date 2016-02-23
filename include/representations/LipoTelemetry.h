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
    uint16_t cells_volatage_mv[12];
    
    int32_t state_of_charge_mAh; // SOC
    int32_t accu_current_mA;
    int32_t accu_deci_temp;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations {
struct LipoTelemetry
    : public ::RepresentationsLipoTelemetry {
} __attribute__((packed));
}
#endif /*__cplusplus*/

#endif /*LIPOTELEMETRY_H*/
