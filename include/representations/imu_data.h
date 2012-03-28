#ifndef _IMUDATA_H_
#define _IMUDATA_H_

#include "representation.h"

/**
 * imu data which are
 * memory mapped in the suzaku
 */
struct IMUData
{
    float temperature;
    float acceleration[3];
    float turn_rate[3];
    float magnetometer[3];
    float orientation[3]; /**< Euler angles in degree. */
} __attribute__((packed));

/**
 * The message which is send by the suzaku
 * including the IMUData
 */
struct IMUDataMessage
{
    struct Representation mBase;
    uint8_t imu_id;
    struct IMUData data;
} __attribute__((packed));

#ifdef __cplusplus
namespace Representations
{
    struct IMUDataMessage : public ::IMUDataMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //_IMUDATA_H_
