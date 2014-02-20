#ifndef REPRESENTATIONS_IMUDATA_H_
#define REPRESENTATIONS_IMUDATA_H_

#include "Representation.h"

/**
 * imu data which are
 * memory mapped in the suzaku
 */
struct IMUData
{
    float temperature;
    float acceleration[3]; /** transmitted  in mm/s^2 -- not what the actual imu output, but what
                             monsterpp uses internally */
    float turn_rate[3];
    float magnetometer[3];
    float quaternion[4]; /** orientation in quaternion as (w,x,y,z) */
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
namespace representations
{
    struct IMUDataMessage : public ::IMUDataMessage {} __attribute__((packed));
}; //of namespace
#endif

#endif //REPRESENTATIONS_IMUDATA_H_
