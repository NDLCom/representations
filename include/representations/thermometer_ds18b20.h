#ifndef REPRESENTATIONS_THERMOMETER_DS18B20_H
#define REPRESENTATIONS_THERMOMETER_DS18B20_H

#include "representation.h"
#include "stdint.h"


/**
 * Data to transmit all register values from the DS18B20 1-Wire
 * chip.
 * This is _not_ meant for a simple temperature measurement, use
 * representations::Temperature for that!
 */
struct ThermometerDS18B20
{
    /*
     * Sruct inheritance the c way: it is always possible to
     * cast a struct Timestamp pointer to struct Representation pointer
     * and access the members (base.mId).
     */
    struct Representation mBase;

    union Rom {
	struct RomFields {
	    uint8_t family;
	    uint8_t serial[6];
	    uint8_t crc;
	}  __attribute__((packed)) fields;
	uint8_t raw[8];
    } __attribute__((packed)) rom;
    union Scratchpad {
	//@see DS18B20 manual: page 7, figure 8.
	struct ScratchpadFields {
	    uint8_t temp_lsb;
	    uint8_t temp_msb;
	    uint8_t t_high;
	    uint8_t t_low;
	    uint8_t conf;
	    uint8_t reserved_ff;
	    uint8_t reserved;
	    uint8_t reserved_10;
	    uint8_t crc;
	}  __attribute__((packed)) fields;
	uint8_t raw[9];
    }  __attribute__((packed)) scratchpad;
} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    struct ThermometerDS18B20 : public ::ThermometerDS18B20 {} __attribute__((packed));
};
#endif

#endif //of guard
