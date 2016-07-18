/**
 * @file include/representations/CPMBTelemetry.h
 *
 * @author Roman Szczuka
 * @date November 2015
 */
#ifndef CPMBTELEMETRY_H
#define CPMBTELEMETRY_H

#include "Representation.h"

struct CPMBTelemetry {
    struct Representation mBase;


    uint8_t ENABLE_INPUT_A_BATTERY1;
    uint8_t ENABLE_INPUT_B_POWER_SUPPLY;
    uint8_t ENABLE_INPUT_C_BATTERY2;
    uint8_t ENABLE_OUTPUT_A_LOAD;
    uint8_t ENABLE_OUTPUT_B_LOAD;

    uint8_t ENB_RE1_BATTARY1_CHARGE;
    uint8_t ENB_RE2_BATTARY2_CHARGE;
    uint8_t ENB_SW1_LIPOWA1_EXT_MODE;
    uint8_t ENB_SW2_LIPOWA2_EXT_MODE;
    uint8_t ENB_SW3_DCDC_CHARGER;

    uint8_t input_sw_a_state;
    uint8_t input_sw_b_state;

    float current_input_a_batt_ampere;
    float current_input_b_ps_ampere;
    float current_input_c_cmmb_ampere;
    float current_ext_battary_ampere;

    float voltage_input_a_batt1_volt;
    float voltage_input_b_ps_volt;
    float voltage_input_c_batt2_volt;
    float voltage_output_a_load_volt;
    float voltage_output_b_load_volt;
    float voltage_power_bus_volt;
    float voltage_cpmb_supply_volt;
	
    float temp_switches;
    uint8_t ENABLE_BATT1_CHARGING;
    uint8_t ENABLE_BATT2_CHARGING;
    uint8_t ENABLE_AUTO_CHARGING;
    uint8_t CPMB_ERROR;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations {
struct CPMBTelemetry
    : public ::CPMBTelemetry {
} __attribute__((packed));
}
#endif /*__cplusplus*/

#endif /*CPMBTELEMETRY_H*/
