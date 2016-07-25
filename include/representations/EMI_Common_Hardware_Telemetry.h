#ifndef EMI_Common_Hardware_Telemetry_H_
#define EMI_Common_Hardware_Telemetry_H_

#include "Representation.h"

//bits are defined in EMI_Common_Hardware_Ctrl.xml

struct EMICommonHardwareTelemetry
{
    struct Representation mBase;
    uint8_t module_mode;
    uint8_t number_of_emi;
    uint16_t switch_control;
    uint16_t switch_status;
    int16_t max_current_battery;
    int8_t camera_angle_ref;
    int8_t led_brightness_ref;
    int8_t camera_angle;
    int8_t led_brightness;
    uint8_t module_error;
    int8_t shovel_state;
    int8_t feet_state;
    uint8_t automatic_mode;
    uint8_t powerdown;
    int16_t temperature;
    uint16_t internal_supply_voltage;
    uint16_t internal_supply_current;
    uint16_t internal_powerbus_voltage;
    uint16_t internal_int_motor_current;


    
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct EMICommonHardwareTelemetry : public ::EMICommonHardwareTelemetry {} __attribute__((packed));
} //of namespace
#endif

#endif 
