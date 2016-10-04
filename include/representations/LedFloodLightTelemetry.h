/**
 * @file include/representations/LedFloodLightTelemetry.h
 *
 * @author Roman Szczuka
 * @date Oktober 2015
 */
#ifndef LedFloodLightTelemetry_H
#define LedFloodLightTelemetry_H

#include "Representation.h"

struct LedFloodLightTelemetry {
    struct Representation mBase;

  
    uint8_t led_1_pwm_percent;
    uint8_t led_2_pwm_percent;
    uint8_t led_3_pwm_percent;
    int16_t led_1_temperature;
    int16_t led_2_temperature;
    int16_t led_3_temperature;
    uint8_t led_overtemperature;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations {
struct LedFloodLightTelemetry
    : public ::LedFloodLightTelemetry {
} __attribute__((packed));
}
#endif /*__cplusplus*/

#endif 
