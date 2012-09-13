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

// This value is passed back if a sensing element might be affected by a short circuit
#define REPRESENTATIONS_SENSOR_ARRAY_AFFECTED (-1)
// This value is passed back if a sensing element probably causes a short circuit
#define REPRESENTATIONS_SENSOR_ARRAY_SHORT    (-2)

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
namespace representations
{
    class SensorArray_calibration: public ::SensorArray_calibration {} __attribute__((packed));
    class SensorArray_matrixData: public ::SensorArray_matrixData {} __attribute__((packed));
};
#endif


#endif //of guard
