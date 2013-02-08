#ifndef REPRESENTATIONS_SENSOR_ARRAY_H
#define REPRESENTATIONS_SENSOR_ARRAY_H

#include "representation.h"
#include "stdint.h"

#define REPRESENTATIONS_SENSOR_ARRAY_VECTOR_LEN 14
#define REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X 7
#define REPRESENTATIONS_SENSOR_ARRAY_MATRIX_Y REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X
#define REPRESENTATIONS_SENSOR_ARRAY_NUMMUXE 3
#define REPRESENTATIONS_SENSOR_ARRAY_CALIBRATION_PARAMS 3
// Use these macros to convert sensorId to (row,col) pair or vice versa
#define REPRESENTATIONS_SENSOR_ARRAY_SENSOR_ID(row,col) ((row) * REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X + (col))
#define REPRESENTATIONS_SENSOR_ARRAY_GET_ROW(id)        ((id) / REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X)
#define REPRESENTATIONS_SENSOR_ARRAY_GET_COL(id)        ((id) % REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X)
// This value is passed back if a sensing element might be affected by a short circuit
#define REPRESENTATIONS_SENSOR_ARRAY_AFFECTED (-1)
// This value is passed back if a sensing element probably causes a short circuit
#define REPRESENTATIONS_SENSOR_ARRAY_SHORT    (-2)

/**
 * \brief This telegram contains one complete sensor array readout
 */
struct SensorArray_matrixData
{
    struct Representation mBase;

    /*The entries could be scaled conductances or scaled forces*/
    int32_t matrix[REPRESENTATIONS_SENSOR_ARRAY_MATRIX_Y][REPRESENTATIONS_SENSOR_ARRAY_MATRIX_X];

} __attribute__((packed));

/**
 * \brief Contains calibration parameters of a single sensor array element
 */
struct SensorArray_calibration
{
    struct Representation mBase;

    /*The unique id of the sensor array element (see REPRESENTATIONS_SENSOR_ARRAY_SENSOR_ID() macro)*/
    uint16_t sensorId;
    /*The current offset removed from sensor value before transmission*/
    int32_t offset;
    /*For each FSR sensor there are 3 parameters which can be adjusted*/
    float calibration_params[REPRESENTATIONS_SENSOR_ARRAY_CALIBRATION_PARAMS];
    /*The size of the sensing area in mm^2*/
    float sensing_area;

} __attribute__((packed));

#ifdef __cplusplus
namespace representations
{
    class SensorArray_calibration: public ::SensorArray_calibration {} __attribute__((packed));
    class SensorArray_matrixData: public ::SensorArray_matrixData {} __attribute__((packed));
};
#endif


#endif //of guard
