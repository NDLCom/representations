#ifndef REPRESENTATIONS_SENSOR_ARRAY_H
#define REPRESENTATIONS_SENSOR_ARRAY_H

#include "representation.h"
#include "stdint.h"

#define REPRESENTATIONS_SENSOR_ARRAY_NUMSENSORS 64

#ifdef __cplusplus
namespace Representations
{
#endif
    struct SensorArray
    {
        /**
         * Sruct inheritance the c way: it is always possible to
         * cast a struct Timestamp pointer to struct Representation pointer
         * and access the members (base.mId).
         */
        struct Representation mBase;

        uint16_t rawValues[REPRESENTATIONS_SENSOR_ARRAY_NUMSENSORS];
    } __attribute__((packed));

    struct AnalogDAQRawInput
    {
        /**
         * Sruct inheritance the c way: it is always possible to
         * cast a struct Timestamp pointer to struct Representation pointer
         * and access the members (base.mId).
         */
        struct Representation mBase;

        uint8_t ChannelX;   // Analog inputs
        uint8_t ChannelY;
        uint8_t ChannelZ;   // Analog output
        uint8_t Gain;
        uint16_t OutputVoltage;
        uint32_t Frequency;
    } __attribute__((packed));

    struct AnalogDAQRawOutput
    {
        /**
         * Sruct inheritance the c way: it is always possible to
         * cast a struct Timestamp pointer to struct Representation pointer
         * and access the members (base.mId).
         */
        struct Representation mBase;

        uint8_t ChannelX;   // Analog inputs
        uint8_t ChannelY;
        uint8_t ChannelZ;   // Analog output
        uint16_t OutputVoltage;
        int32_t MeasuredVoltage;    // Measured Voltage
    } __attribute__((packed));
#ifdef __cplusplus
}; //of namespace
#endif

#endif //of guard
