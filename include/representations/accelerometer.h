#ifndef REPRESENTATIONS_ACCELEROMETER_H
#define REPRESENTATIONS_ACCELEROMETER_H

#include "representation.h"


struct AccelerometerData
{
    /**
     * One measurement of current acceleration in "g" done by LIS3LV02DQ,
     * over all three axis. See AccelerometerConfig to interpret the
     * numbers correctly
     */
    struct Representation mBase;
    int16_t accelX;
    int16_t accelY;
    int16_t accelZ;
} __attribute__((packed));

struct AccelerometerConfig
{
    /**
     * All important/functional configuration and status registers
     * of an LIS3LV02DQ. Can be used to fully access all stuff
     * exept FreeFall-Detection and DirectionDetetion...
     */
    struct Representation mBase;
    uint8_t write;
    uint8_t WHO_AM_I;
    int8_t OFFSET_X;
    int8_t OFFSET_Y;
    int8_t OFFSET_Z;
    int8_t GAIN_X;
    int8_t GAIN_Y;
    int8_t GAIN_Z;
    uint8_t CTRL_REG1;
    uint8_t CTRL_REG2;
    uint8_t CTRL_REG3;
    uint8_t STATUS_REG;
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct AccelerometerData : public ::AccelerometerData {} __attribute__((packed));
    struct AccelerometerConfig : public ::AccelerometerConfig {} __attribute__((packed));
};
#endif

#endif
