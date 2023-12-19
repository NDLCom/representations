/**
 * @file include/representations/ENEPAQ_TINY_BMS.h
 *
 * @author Roman Szczuka
 * @date Dezember 2023
 * id in src/names.c : 115
 */
#ifndef ENEPAQ_TINY_BMS_B
#define ENEPAQ_TINY_BMS_H

#include "Representation.h"

struct ENEPAQ_TINY_BMS {
    struct Representation mBase;
    uint8_t nodeid;
    uint16_t bms_status;
    float voltage;
    float current;
    float SOC_percent;
    float min_cell_volt;
    float max_cell_volt;
    float temp1;
    float temp2;
    float temp3;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations {
struct ENEPAQ_TINY_BMS
    : public ::ENEPAQ_TINY_BMS {
} __attribute__((packed));
}
#endif /*__cplusplus*/

#endif /*ENEPAQ_TINY_BMS_H*/
