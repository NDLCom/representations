/**
 * @file include/representations/LipoTelemetry.h
 *
 * @author Roman Szczuka
 * @date Oktober 2015
 */
#ifndef LIPOTELEMETRY_H
#define LIPOTELEMETRY_H

#include "Representation.h"

struct ModulelektronikLipoTelemetry {
    struct Representation mBase;

    /*cell voltages in mV */
    uint16_t cells[12];
    
	float SOC;
	float akku_current;


} __attribute__((packed));

#ifdef __cplusplus
namespace representations {
class LipoTelemetry
    : public ::LipoTelemetry {
} __attribute__((packed));
}
#endif /*__cplusplus*/

#endif /*LIPOTELEMETRY_H*/
