#ifndef REPRESENTATIONS_SENSOR_ARRAY_H
#define REPRESENTATIONS_SENSOR_ARRAY_H

#include "representation.h"
#include "stdint.h"

#define REPRESENTATIONS_SENSOR_ARRAY_VECTOR_LEN 14
#define REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X 7
#define REPRESENTATIONS_SENSOR_ARRAY_MATRIX_Y REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X
#define REPRESENTATIONS_SENSOR_ARRAY_NUMMUXE 3
#define REPRESENTATIONS_SENSOR_ARRAY_CALIBRATION_PARAMS 4
#define REPRESENTATIONS_SENSOR_ARRAY_SENSOR_ID(row,col) ((row) * REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X + (col))
#define REPRESENTATIONS_SENSOR_ARRAY_GET_ROW(id)        ((id) / REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X)
#define REPRESENTATIONS_SENSOR_ARRAY_GET_COL(id)        ((id) % REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X)

/**
 * \brief This telegram contains the data of all possible channels.
 * a complete measurement
 */
struct SensorArray_matrixData
{
    struct Representation mBase;

    /**
     * Entries are conductances in arbitrary units.
     */
    int32_t matrix[REPRESENTATIONS_SENSOR_ARRAY_MATRIX_Y][REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X];

} __attribute__((packed));

/**
 * \brief This telegram contains the data of all possible channels.
 * a complete measurement
 */
struct SensorArray_vectorData
{
    struct Representation mBase;

    /**
     * \brief Voltage measured in uV.
     * ATTENTION: in the moment one adc-digit is 5V/16Bit=76.3uV, and in
     * this 32bit expression the smallest number will be a 76, which
     * introduces a static offset-error of -0.4%...
     */
    int32_t vectorVoltage_uV[REPRESENTATIONS_SENSOR_ARRAY_VECTOR_LEN];

} __attribute__((packed));

/**
 * \brief Contains the complete data of one specific channel.
 * Vot all channels have always to be transmitted. This one contains also
 * gain-data to be able to intepret it.
 */
struct SensorArray_channelData
{
    struct Representation mBase;

    /** which channel is measured (0-7). */
    uint8_t channelId_x;
    /** which channel is measured (0-7). */
    uint8_t channelId_y;
    /** which channel is measured (0-7). */
    uint8_t channelId_z;
    /**
     * Which instrument instrument amplifier gain was used for this
     * specific measurement.
     */
    uint8_t channelGain;
    /** Measured voltage in uV TODO: warum signed? MS: Weil auch negative Spannungen anliegen können*/
    int32_t channelVoltage_uV;
} __attribute__((packed));

/**
 * \brief Contains calibration parameters of the single sensor array elements
 */
struct SensorArray_calibration
{
    struct Representation mBase;

    /*The size of the sensing area in mm^2*/
    float sensing_area;

    /*For each FSR sensor there are 3 parameters which can be adjusted (and one for offset compensation)*/
    uint16_t sensorId;
    float calibration_params[REPRESENTATIONS_SENSOR_ARRAY_CALIBRATION_PARAMS];

} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    class SensorArray_calibration: public ::SensorArray_calibration {} __attribute__((packed));
    class SensorArray_channelData: public ::SensorArray_channelData {} __attribute__((packed));
    class SensorArray_vectorData: public ::SensorArray_vectorData {} __attribute__((packed));
    class SensorArray_matrixData: public ::SensorArray_matrixData {} __attribute__((packed));
};
#endif


#endif //of guard
