#ifndef EMI_Common_Hardware_Ctrl_H_
#define EMI_Common_Hardware_Ctrl_H_

#include "Representation.h"

//bits are defined in EMI_Common_Hardware_Ctrl.xml

struct EMI_Common_Telemetry
{
    struct Representation mBase;
    uint8_t MODUL_MODE;
    uint8_t NUMBER_OF_EMI;
    uint8_t SWITCH_CONTROL;
    float MAX_CURRENT_ACCU;
    int8_t MPU6050_STATE;
    int8_t LTC680313_STATE;
    uint8_t MODUL_ERROR;
    int8_t EXT_STEPER_STATE;
    uint8_t AUTOMATIC_MODE;
    uint8_t POWERDOWN;
    int16_t TEMPERATURE;
    uint16_t INTERNAL_SUPPLY_VOLTAGE;
    uint16_t INTERNAL_SUPPLY_CURRENT;
    float TEST_SLIDER;
    uint8_t TEST_BUTTON
    
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct EMI_Common_Telemetry : public ::EMI_Common_Telemetry {} __attribute__((packed));
} //of namespace
#endif

#endif //CMMB_TELEMETRY_H_
