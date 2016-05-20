/**
 * @file include/representations/ModulelektronikTelemetry.h
 *
 * @author Martin Zenzes
 * @date July 2015
 */
#ifndef MODULELEKTRONIKTELEMETRY_H
#define MODULELEKTRONIKTELEMETRY_H

#include "Representation.h"

#define MODULELEKTRONIK_STECKWINKEL_ZERO_DEGREE 0
#define MODULELEKTRONIK_STECKWINKEL_NINETY_DEGREE 90
#define MODULELEKTRONIK_STECKWINKEL_ONEEIGHTY_DEGREE 180
#define MODULELEKTRONIK_STECKWINKEL_TWOSEVENTY_DEGREE 270
#define MODULELEKTRONIK_STECKWINKEL_THREESIXTY_DEGREE 360

struct ModulelektronikTelemetry {
    struct Representation mBase;

    /* switched set-state of the high-power cree led */
    uint8_t switch_led_state;
    /* set-state of the electrical enable-switch for the gumstix */
    uint8_t switch_gumstix_state;

    uint8_t switch_top_state;
    uint8_t switch_bottom_state;
    uint8_t switch_battery_state;
    uint8_t switch_payload_state;

    float current_topMotor_ampere;
    float current_PM_ampere;
    float current_bottom_ampere;
    float current_battery_ampere;

    float voltage_top_volt;
    float voltage_bottom_volt;
    float voltage_battery_volt;
    float voltage_payload_volt;

    /* the poti-value of the motor slide, ranging from [0 to 1] */
    float position_topMotor_percent;
	
    float temp_switches;

    uint16_t connection_orientation_top;
    uint16_t connection_orientation_bot;

    uint8_t neighbor_top;
    uint8_t neighbor_bottom;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations {
struct ModulelektronikTelemetry
    : public ::ModulelektronikTelemetry {
} __attribute__((packed));
}
#endif /*__cplusplus*/

#endif /*MODULELEKTRONIKTELEMETRY_H*/
