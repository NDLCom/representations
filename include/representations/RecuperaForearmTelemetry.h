/**
 * @file include/representations/RecuperaForearmTelemetry.h
 *
 * @author Tobias Stark
 * @date 15.05.17
 */
#ifndef RECUPERA_FOREARM_TELEMETRY_H
#define RECUPERA_FOREARM_TELEMETRY_H

#include "Representation.h"

struct RecuperaForearmTelemetry {
    struct Representation mBase;

    uint16_t status;
    int16_t iCHausPosition[4];
    
} __attribute__((packed));

#ifdef __cplusplus
namespace representations {
    struct RecuperaForearmTelemetry
        : public ::RecuperaForearmTelemetry {
    } __attribute__((packed));
}
#endif /*__cplusplus*/

#endif /*RECUPERA_FOREARM_TELEMETRY_H*/
